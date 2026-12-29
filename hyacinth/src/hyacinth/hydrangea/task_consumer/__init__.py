import functools
import logging
import signal
import subprocess
from datetime import UTC, datetime, timedelta
from importlib import resources
from pathlib import Path

import isodate
import pystache

from ...etc import (
    is_stopped,
    protobuf_message_properties,
    time_it,
    to_duration,
    to_timestamp,
)
from ...etc import rabbitmq as open_rabbitmq
from ...protocols.hydrangea_pb2 import Task
from ...protocols.portal_pb2 import EmailTask

logger = logging.getLogger(__name__)


def launch(config, queue):
    if is_stopped():
        return

    working_dir = Path(config["working-dir"])
    connection = open_rabbitmq(config["rabbitmq"])
    channel = connection.channel()
    channel.queue_declare(queue=queue, durable=True, arguments={})
    channel.basic_qos(prefetch_count=1)

    on_message_callback = functools.partial(
        _on_message,
        args=(connection, executor, working_dir, config["cc"], config["bcc"], db_url),
    )

    def handle_shutdown(signum, frame):
        logger.warning("received signal %d, waiting for shutdown...", signum)
        channel.stop_consuming()

    if is_stopped():
        channel.stop_consuming()
    channel.basic_consume(
        queue=queue, on_message_callback=on_message_callback, auto_ack=False
    )

    signal.signal(signal.SIGTERM, handle_shutdown)
    signal.signal(signal.SIGINT, handle_shutdown)

    logger.info("waiting for messages(%s). To exit press CTRL+C", queue)
    channel.start_consuming()
    logger.info("exited")


@time_it
def _execute(working_dir, task: Task):
    working_dir = working_dir / task.sn
    logger.debug("create working folder %s", working_dir)
    working_dir.mkdir(parents=True, exist_ok=False)

    shell = working_dir / "run.sh"
    logger.debug("generate shell file %s", shell)
    with open(shell, "w", encoding="utf-8") as f:
        f.write(task.script)
        f.flush()
    logger.info("execute %s", shell)

    return subprocess.run(
        ["/bin/bash", shell] + list(task.args),
        cwd=working_dir,
        capture_output=True,
        text=True,
    )


def _build_email_task(cc, bcc, args):
    subject = _render("subject.mustache", args)
    body = _render("body.mustache", args)
    logger.debug("email message: %s\n%s", subject, body)

    task = EmailTask(
        subject=subject.strip(),
        body=EmailTask.Body(html=EmailTask.Html.FOUNDATION, content=body),
    )
    for it in cc:
        task.cc.append(EmailTask.Address(email=it))
    for it in bcc:
        task.bcc.append(EmailTask.Address(email=it))

    return task


def _acknowledge_and_publish(channel, delivery_tag, queue, task: EmailTask):
    if not channel.is_open:
        logger.error("channel was closed")
        return
    properties = protobuf_message_properties()
    logger.debug(
        "publish email-send message to %s://%s/%s",
        queue,
        properties.content_type,
        properties.message_id,
    )
    channel.basic_publish(
        exchange="",
        routing_key=queue,
        body=task.SerializeToString(),
        properties=properties,
    )
    channel.basic_ack(delivery_tag=delivery_tag)


def _handle_message(
    connection,
    channel,
    delivery_tag,
    working_dir,
    email_queue,
    cc,
    bcc,
    message,
):
    try:
        launched_at = datetime.now(UTC)

        task = Task()
        task.ParseFromString(message)
        result, elapsed = _execute(working_dir, task)
        logger.debug("%d\n%s\n%s", result.returncode, result.stdout, result.stderr)
        email_task = _build_email_task(
            cc,
            bcc,
            {
                "task": task,
                "status_code": result.returncode,
                "stdout": result.stdout,
                "stderr": result.stderr,
                "launched_at": to_timestamp(launched_at),
                "elapsed": isodate.duration_isoformat(
                    timedelta(microseconds=elapsed / 1_000)
                ),
            },
        )
        logger.debug("save resulting for %s", task.sn)
        # TODO report to rpc

        cb = functools.partial(
            _acknowledge_and_publish, channel, delivery_tag, email_queue, email_task
        )
        connection.add_callback_threadsafe(cb)
    except Exception:
        logger.exception("execute shell-run task")
        cb = functools.partial(
            channel.basic_nack, delivery_tag=delivery_tag, requeue=False
        )
        connection.add_callback_threadsafe(cb)


def _on_message(channel, method, properties, body, args):
    logger.info(
        "receive message(reply to %s) %s %s %s",
        properties.reply_to,
        properties.message_id,
        properties.content_type,
        properties.type,
    )
    connection, executor, working_dir, cc, bcc = args
    delivery_tag = method.delivery_tag
    executor.submit(
        _handle_message,
        connection,
        channel,
        delivery_tag,
        working_dir,
        properties.reply_to,
        cc,
        bcc,
        body,
    )


def _render(name, data):
    root = Path("templates")
    file = resources.files(__package__).joinpath(root / name)
    logger.debug("load template from %s", file)
    tpl = file.read_text(encoding="utf-8")
    return pystache.render(tpl, data)

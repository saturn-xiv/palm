import logging

logger = logging.getLogger(__name__)


def launch_task_worker(config, rabbitmq, task_queue, email_queue):
    logger.info(
        "start a hydrangea task worker, listen on %s, report to %s",
        task_queue,
        email_queue,
    )
    # TODO

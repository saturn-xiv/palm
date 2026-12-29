import logging
import time
import uuid
from functools import wraps
from pathlib import Path

import pika
from google.protobuf.duration_pb2 import Duration
from google.protobuf.timestamp_pb2 import Timestamp
from opensearchpy import OpenSearch

logger = logging.getLogger(__name__)


# https://www.postgresql.org/docs/current/libpq-connect.html#LIBPQ-CONNSTRING-KEYWORD-VALUE
def postgresql(config):
    db_name = config["db-name"]
    user = config["user"]
    host = config["host"]
    port = config["port"]
    logger.debug("open PostgreSql %s@%s:%d/%s", user, host, port, db_name)
    return f"dbname={db_name} user={user} password={config['password']} host={host} port={port} sslmode=disable"


def opensearch(config):
    host = config["host"]
    port = config["port"]

    logger.debug("open OpenSearch http://%s:%d", host, port)
    return OpenSearch(
        hosts=[{"host": host, "port": port}], http_compress=True, use_ssl=False
    )


def rabbitmq(config):
    host = config["host"]
    port = config["port"]
    user = config["user"]
    password = config["password"]
    virtual_host = config["virtual-host"]

    logger.debug("open RabbitMQ %s@%s:%d/%s", user, host, port, virtual_host)
    return pika.BlockingConnection(
        pika.ConnectionParameters(
            host=host,
            port=port,
            virtual_host=virtual_host,
            credentials=pika.PlainCredentials(user, password),
            heartbeat=60,
        )
    )


def is_stopped():
    it = Path(".stop")
    ok = it.is_file()
    if ok:
        logger.warning("file %s exists, will be exited...", it)
    return ok


def time_it(func):
    @wraps(func)
    def wrapper(*args, **kwargs):
        start = time.perf_counter_ns()
        result = func(*args, **kwargs)
        elapsed = time.perf_counter_ns() - start
        logger.debug("%s took %s seconds to run", func.__name__, f"{elapsed:.6f}")
        return (result, elapsed)

    return wrapper


def to_duration(dt):
    it = Duration()
    it.FromNanoseconds(dt)
    return it


def to_timestamp(dt):
    it = Timestamp()
    it.FromDatetime(dt)
    return it


def protobuf_message_properties():
    return pika.BasicProperties(
        content_type="application/protobuf",
        message_id=str(uuid.uuid4()),
        delivery_mode=pika.DeliveryMode.Persistent,
    )

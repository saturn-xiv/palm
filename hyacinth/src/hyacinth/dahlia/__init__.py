import logging
from importlib import resources

import casbin
import casbin_rabbitmq_watcher
import sqlalchemy
import sqlalchemy_adapter

logger = logging.getLogger(__name__)


def update_callback_func(msg):
    logger.debug("receive casbin watcher message: %s", msg)


# https://docs.sqlalchemy.org/en/20/dialects/postgresql.html#dialect-postgresql-psycopg-connect
# https://docs.sqlalchemy.org/en/20/dialects/mysql.html#module-sqlalchemy.dialects.mysql.mariadbconnector
# https://docs.sqlalchemy.org/en/20/dialects/sqlite.html#module-sqlalchemy.dialects.sqlite.pysqlite
def open_enforcer(db, rabbitmq):
    logger.debug(
        "open sqlalchemy adapter postgresql://%s@%s:%d/%s",
        db["user"],
        db["host"],
        db["port"],
        db["db-name"],
    )
    engine = sqlalchemy.create_engine(
        f"postgresql+psycopg://{db['user']}:{db['password']}@{db['host']}:{db['port']}/{db['db-name']}?sslmode=disable",
        pool_size=int(db["pool-size"]),
        pool_pre_ping=True,
    )
    adapter = sqlalchemy_adapter.Adapter(engine=engine)

    logger.debug(
        "open rabbitmq watcher %s@%s:%d/%s",
        rabbitmq["user"],
        rabbitmq["host"],
        rabbitmq["port"],
        rabbitmq["virtual-host"],
    )
    watcher = casbin_rabbitmq_watcher.new_watcher(
        host=rabbitmq["host"],
        port=rabbitmq["port"],
        username=rabbitmq["user"],
        password=rabbitmq["password"],
        virtual_host=rabbitmq["virtual-host"],
        key="dahlia.casbin",
    )
    watcher.set_update_callback(update_callback_func)

    # https://casbin.apache.org/docs/supported-models/
    model_file = resources.files("dahlia.assets").joinpath("rbac_model.conf")
    logger.debug("load casbin model from %s", model_file)
    with resources.as_file(model_file) as model:
        enforcer = casbin.Enforcer(model.as_posix(), adapter)
        enforcer.set_watcher(watcher)
        return enforcer

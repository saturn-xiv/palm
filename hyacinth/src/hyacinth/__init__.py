import argparse
import logging
import os
import tomllib
from importlib.metadata import metadata, version


# from . import rbac
# from .oauth2.google import Server as GoogleOauth2Server
# from .protocols import oauth2_pb2, oauth2_pb2_grpc, rbac_pb2, rbac_pb2_grpc
# from .rbac.server import Server as RbacServer
from .rpc import launch as launch_grpc_server

logger = logging.getLogger(__name__)


def main():
    meta = metadata(__package__)
    parser = argparse.ArgumentParser(
        description=meta["Summary"],
        formatter_class=argparse.ArgumentDefaultsHelpFormatter,
    )
    parser.add_argument(
        "-v", "--verbose", action="version", version=version(__package__)
    )
    subparsers = parser.add_subparsers(
        dest="command", required=False, help="Available subcommands"
    )

    debug_short = "-d"
    debug_long = "--debug"
    debug_help = "run on debug mode"
    port_default_value = 8080
    config_short = "-c"
    config_long = "--config"
    config_default_value = "config.toml"
    config_help = f"config file path(default: {config_default_value})"

    rpc_server_parser = subparsers.add_parser(
        "rpc", help="Launch a gRPC server")
    rpc_server_parser.add_argument(debug_short, debug_long, action="store_true",
                                   help=debug_help)
    rpc_server_parser.add_argument(
        config_short, config_long, default=config_default_value, help=config_help
    )
    rpc_server_parser.add_argument("-s", "--tls", action="store_true",
                                   help="with mutal-TLS mode")
    rpc_server_parser.add_argument("-p", "--port", type=int,
                                   default=port_default_value, help=f"port to listen(default: {port_default_value})")
    rpc_server_parser.add_argument(
        "-w", "--workers", type=int, default=os.cpu_count(), help="max of workers"
    )
    rpc_server_parser.set_defaults(func=__handle_rpc_server)

    hydrangea_task_worker_parser = subparsers.add_parser(
        "hydrangea-task-worker", help="Launch a hydrangea-task worker")
    hydrangea_task_worker_parser.add_argument(debug_short, debug_long, action="store_true",
                                              help=debug_help)
    hydrangea_task_worker_parser.add_argument(
        config_short, config_long, default=config_default_value, help=config_help
    )
    hydrangea_task_worker_parser.add_argument(
        "-q", "--queue", required=True, help="task queue"
    )
    hydrangea_task_worker_parser.set_defaults(
        func=__handle_hydrangea_task_worker_parser)

    args = parser.parse_args()
    if hasattr(args, "func"):
        args.func(args)
    else:
        parser.print_help()


def __handle_rpc_server(args: argparse.Namespace) -> None:
    __setup_logger(args)
    logger.debug("load configuration from %s", args.config)
    with open(args.config, "rb") as file:
        config = tomllib.load(file)
    launch_grpc_server(config, args.port, args.workers, args.tls)


def __handle_hydrangea_task_worker_parser(args: argparse.Namespace) -> None:
    __setup_logger(args)
    logger.debug("load configuration from %s", args.config)
    with open(args.config, "rb") as file:
        config = tomllib.load(file)


def __setup_logger(args: argparse.Namespace) -> None:
    logging.basicConfig(
        format="%(asctime)s %(levelname).1s %(message)s",
        level=logging.DEBUG if args.debug else logging.INFO,
    )
    logger.debug("running on debug mode")

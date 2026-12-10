#!/bin/bash

set -e

sudo rabbitmqctl list_exchanges --vhost palm.testing
sudo rabbitmqctl list_queues --vhost palm.testing
sudo rabbitmqctl list_bindings --vhost palm.testing

#!/bin/bash

set -e

sudo systemctl restart rabbitmq.service
sudo rabbitmqctl delete_vhost palm.testing
sudo rabbitmqctl add_vhost palm.testing
sudo rabbitmqctl set_permissions -p palm.testing www ".*" ".*" ".*"

echo 'done.'

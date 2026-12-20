#!/bin/bash

set -e

export CODE="palm-spring"
export NAME="spring"

if [ ! -f $PWD/authorized_keys ]
then
    echo "Couldn't found authorized_keys file"
    exit 1
elif ! docker container inspect "$NAME" > /dev/null 2>&1
then
    echo "create container $NAME"
    docker run -d --name $NAME --hostname=palm --network host -v $PWD:/mnt:z $CODE
    exit 0
elif [ "$(docker inspect -f '{{.State.Status}}' $NAME)" = "running" ]
then
    echo "container $NAME is active!"
    exit 0
elif [ -n "$(docker ps -a -q -f name="^${NAME}$")" ]
then
    echo "start container $NAME"
    docker start $NAME
    exit 0
fi

exit 0

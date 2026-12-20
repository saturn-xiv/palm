#!/bin/sh

export AWS_ACCESS_KEY_ID="www"
export AWS_SECRET_ACCESS_KEY="change-me"
export S3_BUCKET="default"

/usr/local/bin/weed mini -ip=0.0.0.0 -dir=/var/lib/seaweedfs/data

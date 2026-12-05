#!/bin/bash

set -e

# https://kbrl.gov.mm/search
export KBRL_HOME=$PWD/tmp/kbrl

function download_pdf() {
    local file=$KBRL_HOME/${2}.pdf
    if [ -f $file ]
    then
        echo "skip $file"
    else
        echo "download https://kbrl.gov.mm/api/assets/$1/download => $file"
    fi
}

if [ ! -d $KBRL_HOME ]
then
    mkdir -p $KBRL_HOME
fi

# Tripitaka Pali Texts in Sixth Synod Edition
for i in {1..40}; do
    download_pdf $((i + 4355)) $(printf "%06d" "$i")
done

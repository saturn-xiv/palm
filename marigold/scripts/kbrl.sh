#!/bin/bash

set -e

# Kaba Aye Buddha Research Library - Myanmar's Department for the Promotion and Propagation of the Sāsana (DPPS)
# https://kbrl.gov.mm/search
export KBRL_HOME=$PWD/tmp/kbrl

function download_pdf() {
    local url=https://kbrl.gov.mm/api/assets/$1/download
    local file=$KBRL_HOME/${2}.pdf
    if [ -f $file ]
    then
        echo "skip $file"
    else
        echo "download $url => $file"
        wget -O $file $url
    fi
}

if [ ! -d $KBRL_HOME ]
then
    mkdir -p $KBRL_HOME
fi

# Tripitaka Pali Texts in Sixth Synod Edition 01~40
# Atthakatha(Commentaries) in Sixth Synod Edition 41~91
# Tika(Sub-Commentaries) in Sixth Synod Edition 92~117
# Nissaya(Word-by-word Translation) of Tipitaka in Sixth Synod Edition 118~125
for i in {1..125}; do
    download_pdf $((i + 4354)) $(printf "%06d" "$i")
    sleep $(shuf -i 60-120 -n 1)
done

echo 'done.'
exit 0

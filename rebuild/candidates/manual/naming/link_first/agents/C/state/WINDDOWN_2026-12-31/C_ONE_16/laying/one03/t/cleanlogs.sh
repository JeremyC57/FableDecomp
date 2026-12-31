#!/bin/bash
# cleanlogs.sh KIT: scratch paths in the kit's logs become $S
sed -i "s#/tmp/claude-0/s/912842151751/scratchpad#\$S#g" $(find $KITS/$1/logs -type f); grep -l "/tmp/claude\|scratchpad" -r $KITS/$1 || echo "no scratch path left"

#!/bin/bash
# wait for the CODA build (pid $1), then build and pre-check GEN_OPEN_1
while kill -0 $1 2>/dev/null; do sleep 5; done
unset GP; $L/mk6.sh GEN_OPEN_1 $KEEP/GEN_OPEN_1 > $L/logs/mk_open1.log 2>&1; echo "MK_RC $?" >> $L/logs/mk_open1.log

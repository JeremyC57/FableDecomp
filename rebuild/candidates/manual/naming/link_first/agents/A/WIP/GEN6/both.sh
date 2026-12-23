#!/bin/bash
# both.sh KIT KDIR LOGNAME [--headers]: build, then pre-check when the build went through
$L/mk6.sh $1 $2 $4 > $L/logs/mk_$3.log 2>&1 || { echo "MK FAILS" >> $L/logs/mk_$3.log; echo BOTH_END >> $L/logs/mk_$3.log; exit 1; }
$L/pre6.sh $1 > $L/logs/pre_$3.log 2>&1; echo BOTH_END >> $L/logs/mk_$3.log

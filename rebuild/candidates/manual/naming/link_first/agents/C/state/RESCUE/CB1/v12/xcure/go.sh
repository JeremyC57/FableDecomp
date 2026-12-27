#!/bin/bash
# go.sh ADDR...: link, compile, own bytes and class tables of drafts
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; U=$L/v12/xcure; python3 $U/link.py; for a in "$@"; do rm -f $U/obj/$a.obj; done; bash $U/comp.sh "$@" 2>&1 | grep -v "^o2 rows\| ok \["; python3 $U/own.py "$@" 2>&1 | grep -v "^\[(" | cut -c1-600; python3 $U/tabchk.py "$@" 2>&1 | grep -v "^\[("
python3 $U/copies.py "$@" 2>&1 | grep -v "^\[("

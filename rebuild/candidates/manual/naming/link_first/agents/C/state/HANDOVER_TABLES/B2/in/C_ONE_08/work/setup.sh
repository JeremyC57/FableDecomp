#!/bin/bash
# setup.sh : makes the working files of this folder from the tree of the head: ADDR.tsv (joined), the .pkl files, texts/ (from patches/), t/hdr.   About one minute, no compiler run.
#   export S=<scratchpad with wine/env.sh>; export W=<tree of the head, default $S/wt_coord>; export CENSUS=<cache of the object census, default $S/census/cache>; bash setup.sh
# Run it again after every new head. It writes only into this folder and never touches w/ (your own texts). Ends SETUP OK, or says what is missing.
cd "$(dirname "$0")" && source ./env1.sh && exec nice -n 19 python3 -B setup.py

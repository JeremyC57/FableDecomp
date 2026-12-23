#!/bin/bash
# release.sh PID HOLDER... : when PID has ended, end my lock holder processes
p=$1; shift; while [ -d /proc/$p ]; do sleep 1; done; kill "$@"; echo "released $(date)"

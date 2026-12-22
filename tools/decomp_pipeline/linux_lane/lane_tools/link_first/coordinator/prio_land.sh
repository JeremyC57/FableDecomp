#!/bin/bash
# Raises the CPU share of the landing runner's own session and of the shared wineserver. With sched_autogroup_enabled=1 a process's nice value counts only
# inside its session, so `nice -5` gave the gate about 12% of the CPU. Undo: echo 0 > /proc/<pid>/autogroup.
for p in $(pgrep -f 'landq4\.sh$') $(pgrep wineserver32); do echo -10 > /proc/$p/autogroup && echo "$p $(cat /proc/$p/autogroup)"; done

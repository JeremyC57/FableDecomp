#!/bin/bash
# runs under trial.lock (tq.sh "!" line), so tabtool must not take it again
env -i HOME=$HOME PATH=$PATH TRIALLOCK=1 bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/r2s/tabtool.sh /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/tt /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/tables.tsv > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/tt.log 2>&1; echo TT_DONE >> /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/tt.log

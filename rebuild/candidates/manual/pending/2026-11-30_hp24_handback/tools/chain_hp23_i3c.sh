#!/usr/bin/env bash
# chain_hp23_i3c.sh: item 3 includer proof: equiv_check (eq_hp23_i3.sh), then the includers compiled on root_new3 (incl_hp23_i3.sh). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
bash $A/tools/eq_hp23_i3.sh
bash $A/tools/incl_hp23_i3.sh
echo JOBDONE > $A/work/chain_i3c.done

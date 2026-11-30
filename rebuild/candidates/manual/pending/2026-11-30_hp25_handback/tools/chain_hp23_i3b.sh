#!/usr/bin/env bash
# chain_hp23_i3b.sh: item 3 after the explicit ~deque specialization declaration: recompile (cc_hp23_i3.sh), pk + grades (job_hp23_i3.sh),
# then the definer link on the census objects already built (link_hp23_i3b.sh). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
for d in g_i3n g_i3s g_i3sl pay_i3; do [ -e $A/work/$d ] && mv $A/work/$d $A/work/${d}_v1; done
bash $A/tools/cc_hp23_i3.sh
bash $A/tools/job_hp23_i3.sh
bash $A/tools/link_hp23_i3b.sh
echo JOBDONE > $A/work/chain_i3b.done

#!/bin/bash
# incproof.sh <overlay dir> <out prefix>: transitive includer proof (BEH14 brief): every landed row source / test that includes any overlay header
# (revinc.py, direct or through rebuild/include headers), preprocessed (clang -E -P) with and without the overlay (pp1.sh). Writes
# <out>_includers.txt and <out>_pp.txt; prints "N SAME / M DIFF / K ERR".
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
O=$1; P=$2; : > ${P}_inc.tmp
for h in $(cd $O && find . -name '*.h' | sed 's#^\./##'); do python3 $A/tools/revinc.py $h >> ${P}_inc.tmp; done
sort -u ${P}_inc.tmp | grep "^/" > ${P}_includers.txt; rm -f ${P}_inc.tmp
cd $W; cat ${P}_includers.txt | xargs -P 8 -n 1 bash $A/tools/pp1.sh $O > ${P}_pp.txt 2>/dev/null
echo "$(wc -l < ${P}_includers.txt) includers: $(grep -c ^SAME ${P}_pp.txt) SAME / $(grep -c ^DIFF ${P}_pp.txt) DIFF / $(grep -c ^ERR ${P}_pp.txt) ERR"

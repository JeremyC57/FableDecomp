#!/usr/bin/env bash
# job_trk2.sh: base then B2 tracker dry runs, sequential (job_trk.sh each), then the compare.
W=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfb1/P2
bash $W/tools/job_trk.sh base - ; bash $W/tools/job_trk.sh B2 $W/tracker/spec_B2.json
python3 -I -B $W/tools/trkdiff569.py $W/work/trk/base/status/rec.json $W/work/trk/B2/status/rec.json > $W/tracker/trkdiff_B2.txt 2>&1
echo TRK_DONE > $W/work/trk/done

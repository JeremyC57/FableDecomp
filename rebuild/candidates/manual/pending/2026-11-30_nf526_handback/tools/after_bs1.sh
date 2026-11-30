#!/usr/bin/env bash
# serial follow-on compiles after the bs1 drive (one heavy job at a time): symbol classes, then the non-leaf check on 4 rows
: ${S:?}; W=$S/w22/agentNF526; source $S/wine/env.sh >/dev/null 2>&1; export LANDVERIFY_WORK=$W/work/lv PYTHONDONTWRITEBYTECODE=1
timeout 900 python3 $W/tools/symclass501.py sc 012245f0 'WATER|g_angle' > $W/work/symclass.txt 2>&1
timeout 900 python3 $W/tools/symclass501.py sc 0121ac30 'FORTY_FIVE' >> $W/work/symclass.txt 2>&1
timeout 900 python3 $W/tools/symclass501.py sc 005d8ef0 'FORTY_FIVE' >> $W/work/symclass.txt 2>&1
bash $W/tools/drive_nl.sh nl $W/work/nl4.txt $W/work/trk_pre/rec.json
echo AFTER_DONE > $W/work/after_bs1.done

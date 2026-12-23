#!/bin/bash
# filmtest.sh <game folder> <tag> <display number> <go script>: the exact steps of newgame.sh up to the video error, one picture every 3 s with its second
G=$S/run_retail; export DISPLAY=:$3 WD="err+all,warn+quartz,warn+wmvcore,warn+qasf,warn+winegstreamer,+loaddll"; pgrep -f "Xvfb :$3" >/dev/null || { nohup setsid Xvfb :$3 -screen 0 1280x960x24 >/dev/null 2>&1 </dev/null & sleep 2; }
rm -f $G/log/$2_*.png; sed "s/DISPLAY=:77/DISPLAY=:$3/" $G/$4 > $S/log/go_$2.sh; T0=$(date +%s)
nohup setsid bash $S/log/go_$2.sh $1 $G/log/$2.log 185 >/dev/null 2>&1 </dev/null &
( while sleep 3; do s=$(( $(date +%s)-T0 )); [ $s -gt 170 ] && break; import -window root -resize 25% $G/log/$2_$(printf %03d $s).png; done ) & W=$!
sed "s/DISPLAY=:77/DISPLAY=:$3/" $G/gc.sh > $S/log/gc_$2.sh
sleep 12; python3 $G/x.py click 372 669; sleep 7; python3 $G/x.py click 372 669; sleep 14; bash $S/log/gc_$2.sh 296 867; sleep 7; bash $S/log/gc_$2.sh 640 500; sleep 7; bash $S/log/gc_$2.sh 1130 867; sleep 8; bash $S/log/gc_$2.sh 640 416
wait $W; montage -label '%t' $G/log/$2_???.png -tile 7x -geometry +2+2 $G/log/$2_all.png; echo done $2; grep -aE "err:|warn:(quartz|wmv|qasf|winegst)" $G/log/$2.log | cut -c1-160 | sort | uniq -c | sort -rn | head -12

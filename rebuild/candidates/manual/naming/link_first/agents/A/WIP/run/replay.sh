#!/bin/bash
# replay.sh <game folder> retail|build2 <recording in C:\rec> <trace file>: a fresh profile, New Game with the recording played back, the film skipped, the hero traced for 170 s
G=$S/run_retail; export DISPLAY=:77; for p in $(pgrep -f "^timeout [0-9]+ wine Fable.exe"); do kill $p; done; sleep 2
D="$G/prefix/drive_c/users/root/Documents/My Games/Fable/Saves"; [ -d "$D" ] && mv "$D" $G/saves_$(date +%s)
nohup setsid bash $G/go.sh $1 $G/log/play_$2.log 420 > /dev/null 2>&1 < /dev/null &
sleep 12; python3 $G/x.py click 372 669; sleep 7; python3 $G/x.py click 372 669; sleep 9; for i in 1 2 3; do python3 $G/x.py key Escape; sleep 3; done; $G/gc.sh 640 500; sleep 5; $G/gc.sh 1130 867; sleep 7
P=$(pgrep -x Fable.exe | head -1); python3 -I $S/log/recswitch.py $P $2 load "C:\\rec\\$3"; $G/gc.sh 640 416
nohup setsid python3 $S/log/hero.py $P $2 230 $4 > /dev/null 2>&1 < /dev/null &
# the film holds the world still: Escape only while the frame stands still at a picture
last=x; for i in $(seq 1 30); do sleep 2; f=$(python3 $S/log/wframe.py $P $2); if [ "$f" = "$last" ] && [ "${f:-0}" -gt 40 ] && [ "$f" -lt 80 ]; then python3 $G/x.py key Escape; sleep 3; f=$(python3 $S/log/wframe.py $P $2); fi; [ "${f:-0}" -gt 80 ] && break; last=$f; done; echo "world runs from frame $f"

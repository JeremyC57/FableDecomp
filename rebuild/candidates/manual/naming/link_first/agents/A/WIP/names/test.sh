#!/bin/bash
# test.sh record <exe> <name> | play <exe> <recording> <seconds>: the recorder in Wine on :77; record = New Game, film skipped, message clicked away, a walk
G=$S/run_retail; export WINEPREFIX=$G/prefix WINEARCH=win32 WINEDLLOVERRIDES="mscoree,mshtml=" LIBGL_ALWAYS_SOFTWARE=1 DISPLAY=:77 WINEDEBUG=-all; cd $S/run_rec/game
D="$G/prefix/drive_c/users/root/Documents/My Games/Fable/Saves"; [ -d "$D" ] && mv "$D" $G/saves_$(date +%s)
[ $1 = play ] && rm -f $3_play.txt
timeout 2400 wine fablerec.exe $1 $2 $3 -now > $S/run_rec/$1_$2.out 2>&1 < /dev/null & R=$!
gp(){ pgrep -f "^${1%.exe}.exe|\\\\${1}$" | head -1; }
sleep 13; python3 $G/x.py click 372 669; sleep 7; python3 $G/x.py click 372 669; sleep 9; for i in 1 2 3; do python3 $G/x.py key Escape; sleep 3; done; $G/gc.sh 640 500; sleep 5; $G/gc.sh 1130 867; sleep 7; $G/gc.sh 640 416
T=$S/run_rec/game/$3"01_1.txt"; [ $1 = play ] && T=$S/run_rec/game/$3_play.txt
if [ $1 = record ]; then
  for i in $(seq 1 60); do sleep 1; l=$(tail -1 $T 2>/dev/null | cut -f2); [ "$l" = "$p" ] && [ "${l:-0}" -gt 20 ] && { [ -z "$esc" ] && { sleep 4; python3 $G/x.py key Escape; esc=1; }; }; p=$l; [ "${l:-0}" -gt 100 ] && break; done
  for i in $(seq 1 150); do sleep 1; tail -1 $T | awk -F'\t' '{exit !($2>300&&$4==1)}' && break; done
  sleep 2; for i in 1 2 3; do python3 $G/x.py rel 2 0 press; sleep 1.2; done; python3 $G/x.py hold w 4; python3 $G/x.py rel 300 0; python3 $G/x.py hold w 4; python3 $G/x.py rel -500 0; python3 $G/x.py hold w 4; python3 $G/x.py hold a 3; sleep 2
else for i in $(seq 1 $4); do sleep 1; kill -0 $R 2>/dev/null || break; grep -q "recording is over" $T 2>/dev/null && break; done; fi
import -window root $S/run_rec/$1_$2.png; for q in $(ps -eo pid,comm | awk -v e="$2" '$2==substr(e,1,15){print $1}'); do kill $q; done; wait $R; echo "done $1 $2"; tail -2 $T

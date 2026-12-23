#!/bin/bash
# recrun.sh <game folder> retail|build2 <name> [replay file]: a fresh profile, New Game, a key held from second 5 to second 25; writes C:\rec\<name>.dat, or plays the given recording back
G=$S/run_retail; export DISPLAY=:77; for p in $(pgrep -f "^timeout [0-9]+ wine Fable.exe"); do kill $p; done; sleep 2
D="$G/prefix/drive_c/users/root/Documents/My Games/Fable/Saves"; [ -d "$D" ] && mv "$D" $G/saves_$(date +%s)
nohup setsid bash $G/go.sh $1 $G/log/$3.log 300 > /dev/null 2>&1 < /dev/null &
sleep 12; python3 $G/x.py click 372 669; sleep 7; python3 $G/x.py click 372 669; sleep 9; for i in 1 2 3; do python3 $G/x.py key Escape; sleep 3; done; $G/gc.sh 640 500; sleep 5; $G/gc.sh 1130 867; sleep 7
P=$(pgrep -x Fable.exe | head -1); python3 -I $S/log/recswitch.py $P $2 save "C:\\rec\\$3.dat"; $G/gc.sh 640 416
sleep 5; python3 $G/x.py hold w 20
sleep 1; ls -la $G/prefix/drive_c/rec/$3.dat

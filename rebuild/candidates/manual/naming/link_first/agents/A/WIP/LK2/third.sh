. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/LK2/chainenv.sh
unset FORCE PARTIAL; export EXE=$L/exe_third TAIL=40
until grep -q "^carry ended\|^carry FAILED" $L/carry4.log; do sleep 5; done
grep -q "^carry ended rc 0" $L/carry4.log || { echo "third FAILED: carry"; exit 1; }
nice -n 10 bash $L/chainrun.sh lp4 root out4 || { echo "third FAILED: chain"; exit 1; }
nice -n 10 bash $L/chainrun.sh lp4 root out4 "" exe; echo "third ended rc $?"

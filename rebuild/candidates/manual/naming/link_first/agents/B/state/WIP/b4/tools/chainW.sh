# chainW.sh PID KDIR:KIT ... : wait for process PID, then chainN
p=$1; shift; while [ -d /proc/$p ]; do sleep 5; done; exec bash /opt/fable_lane/p9_b4/tools/chainN.sh "$@"

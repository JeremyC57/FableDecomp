# after.sh PID KDIR:KIT ... : wait for process PID, then chainN
source /opt/fable_lane/p9_b4.env; p=$1; shift; while [ -d /proc/$p ]; do sleep 5; done; exec bash $S/p9_b4/tools/chainN.sh "$@"

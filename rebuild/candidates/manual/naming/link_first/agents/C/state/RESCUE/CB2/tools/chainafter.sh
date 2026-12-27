# chainafter.sh PID KIT.. : when process PID has ended, the chains of the kits one after the other
P=$1; shift; while kill -0 $P 2>/dev/null; do sleep 5; done; for k in "$@"; do bash $S/lanes/CB2/tools/chain.sh $k; done

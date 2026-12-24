# after.sh PID CMD...: wait for a pid, then run
P=$1; shift; while kill -0 $P 2>/dev/null; do sleep 5; done; "$@"

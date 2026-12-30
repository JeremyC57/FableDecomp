# tmo.sh SECONDS CMD..: runs CMD; a cl.exe of this lane (nt2/obj) older than SECONDS is stopped
n=$1; shift; "$@" & p=$!; while kill -0 $p 2>/dev/null; do sleep 2; ps -eo pid,etimes,args | awk -v n=$n '/cl.exe .*CD2.nt2.obj/ && !/awk/ && $2>n{print $1}' | while read q; do echo "cl.exe $q stopped"; kill $q; done; done; wait $p

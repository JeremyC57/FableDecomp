# q.sh ROW..: cure/ROW.cpp (when there) to src, one compile, own function against Fable.exe, copies that differ
. SCRATCH/lanes/CD2/nt2/env.sh
for r in "$@"; do [ -f cure/$r.cpp ] && cp cure/$r.cpp src/$r.cpp; rm -f obj/n/$r.obj; nice -n 19 python3 all.py $r; [ -f obj/n/$r.obj ] && nice -n 19 bash two.sh $r $L/nt2/obj/n/$r.obj | grep -v "READ ALL" | cut -c1-260; done

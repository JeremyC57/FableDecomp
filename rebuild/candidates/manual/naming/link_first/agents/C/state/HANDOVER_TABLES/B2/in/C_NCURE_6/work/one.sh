# one.sh ROW FILE [flags]: one trial against Fable.exe, with copies
export S=SCRATCH W=SCRATCH/wt_cb3_t FABLE_ROOT=SCRATCH/wt_cb3_t; source SCRATCH/wine/env.sh >/dev/null 2>&1; export S=SCRATCH W=SCRATCH/wt_cb3_t FABLE_ROOT=SCRATCH/wt_cb3_t FABLE_REPO=SCRATCH/wt_cb3_t
r=$1; f=$2; shift 2; [ $# -gt 0 ] || set -- pk
flock -s SCRATCH/lanes/head3.lock nice -n 19 timeout 45 python3 -B SCRATCH/lanes/CB3/nc6/mv.py $f $r "$@" 2>&1

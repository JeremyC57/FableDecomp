# run.sh KITDIR ROW FUNC_PART: inline decisions of one source (diagnosis)
source @SCRATCH@/lanes/CB3/ht.sh; export S; source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$W C2PRIO_RUNS=@SCRATCH@/lanes/CB3/research/inl/runs FABLE_HDR_OVERLAY=@SCRATCH@/lanes/CB3/research/$1/hdr_ov PYTHONDONTWRITEBYTECODE=1
mkdir -p @SCRATCH@/lanes/CB3/research/$1/hdr_ov/engine; cp @SCRATCH@/lanes/CB3/research/$1/hdr/*.h @SCRATCH@/lanes/CB3/research/$1/hdr_ov/engine/ 2>/dev/null
cd $W; flock @SCRATCH@/lanes/trial.lock nice -n 19 timeout 700 python3 @SCRATCH@/lanes/CB3/research/inl/host.py @SCRATCH@/lanes/CB3/research/$1/src/$2.cpp @SCRATCH@/lanes/CB3/research/inl/$1.json > @SCRATCH@/lanes/CB3/research/inl/$1.out 2>&1; tail -5 @SCRATCH@/lanes/CB3/research/inl/$1.out | cut -c1-600
python3 @SCRATCH@/lanes/CB3/research/inl/an.py @SCRATCH@/lanes/CB3/research/inl/$1.json "$3"

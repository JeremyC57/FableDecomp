# dtorflag.sh REGEX: destructor of each class whose name matches, in the type records of both PDBs, with its compiler-generated flag (meth.py on the type streams kept in $L/nv/tpi)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/cb.sh; cd $LT/plan4_lane/p4a/vft1/pdb; for p in Ego_r FableWin; do echo "$p"; PYTHONDONTWRITEBYTECODE=1 python3 meth.py $L/nv/tpi/$p "$1"; done

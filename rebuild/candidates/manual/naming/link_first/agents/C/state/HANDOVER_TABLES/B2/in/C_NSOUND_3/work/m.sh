# m.sh ROW..: mut2.py per row into kk/ROW.log
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null; cd $S/lanes/CD2/n3; mkdir -p kk; for r in "$@"; do python3 mut2.py $r > kk/$r.log 2>&1; done

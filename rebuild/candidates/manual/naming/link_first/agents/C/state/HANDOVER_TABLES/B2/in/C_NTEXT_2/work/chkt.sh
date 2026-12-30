# chk.sh: clash check and gate step 6b on the trial objects bk/obj (rows of in/C_NTEXT_2)
export PYTHONDONTWRITEBYTECODE=1
export GIT_DIR=SCRATCH/lanes/CD2/nt2/g.git; exec 7>>SCRATCH/lanes/head4.lock; flock -s 7
K=C_NTEXT_2; source SCRATCH/lanes/CD2/cb.sh; export L S FABLE_EXE; export FABLE_ROOT=$L/tree FABLE_REPO=$L/tree;   # headers of the reading tree, not of wt_cd2, that can stand at an older head (then cl hangs on a missing header)
 Q=$L/qk/$K/c; rm -rf $Q; mkdir -p $Q; V=$L/nv/vtp/$K; rm -rf $V; mkdir -p $V/h $V/n
for r in $(cat $L/in/$K/rows.txt); do for x in h n; do cp $L/nt2/obj/$x/$r.obj $V/$x/; ln -s $V/$x/$r.obj $Q/$r.$x.obj; done; done
exec 8>$S/lanes/trial4.lock; flock 8
nice -n 19 python3 $L/nt2/clash_t.py $K > $L/nt2/out/clash.txt 2>&1; echo "clash rc $?"; tail -3 $L/nt2/out/clash.txt | cut -c1-300
(cd $L/tree; nice -n 19 python3 $L/nt2/sd6b_t.py $K) 2>&1 | tail -40 | cut -c1-300; echo CHKDONE

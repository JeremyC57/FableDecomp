# presha.sh KIT: all short checks after the preb and the README: neqold, usedcol, overlap, fresh, local models, thinof, helpers, pdb signatures, then the stage sha
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/ht.sh; K=$1
echo "== neqold"; python3 $L/tools/neqold.py $K readme 2>&1 | tail -12 | cut -c1-300; echo "== usedcol"; python3 $L/tools/usedcol.py $K 2>&1 | tail -12 | cut -c1-300
echo "== ovl"; bash $L/tools/ovl.sh $K 2>&1 | tail -3 | cut -c1-300; echo "== fresh"; bash $L/tools/fresh.sh $K 2>&1 | tail -3 | cut -c1-300
echo "== local"; (source $L/n.sh; cd $W; python3 $LT/coordinator/kit/local_models.py $KITS/$K 2>&1 | tail -4 | cut -c1-300); echo "== thinof"; bash $S/lanes/CB2/tools/thinof_kit.sh $KITS/$K 2>&1 | tail -3 | cut -c1-300
echo "== helpers"; python3 $L/tools/helpers.py $K 2>&1 | tail -4 | cut -c1-300; echo "== pdbsig"; python3 $LT/link_first/coordinator/pdb_sig_check.py $L/in/$K/HAND.tsv 2>&1 | tail -4 | cut -c1-300
echo "== sha"; (cd $KITS/$K/stage; find . -type f | sort | xargs sha1sum | sha1sum)

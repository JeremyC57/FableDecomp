# fin2.sh KIT BASE: a kit of the predicate classes after its chain: copy by copy section, two-emitter section, small changes, checks (local models, overlap, step 6b/4c/4d in the gate tree if clean)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/n.sh; cd $L; K=$1
python3 tools/predsay.py $K | tail -4; python3 tools/prhome.py $K readme | cut -c1-260; python3 tools/small.py $K $2 readme | tail -2; python3 tools/vtident.py $K
cd $W; python3 $LT/coordinator/kit/local_models.py $KITS/$K | tail -4; bash $L/tools/ovl.sh $K | tail -2

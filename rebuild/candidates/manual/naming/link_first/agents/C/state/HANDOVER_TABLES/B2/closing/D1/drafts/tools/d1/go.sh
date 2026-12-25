# go.sh KIT: every check on the inputs of a kit: header policy, all4.sh (vtpre, uckpre, tests, local models, slots, leaf, census checks, slot0), selection, sd6b
K=$1; S=SDIR; L=$S/lanes/CB3; export S; source $L/ht.sh; cd $W
python3 $L/d1/hdrpol.py $K | tail -3; bash $L/d1/all4.sh $K; python3 $L/d1/selall.py $K; python3 $L/tools/sd6b.py $K | cut -c1-260 | tail -8; echo GODONE

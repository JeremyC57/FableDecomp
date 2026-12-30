cd $L/x24
for k in noni_0056ad40 noauto_00859a70 noeq_00859a70 noforce_00f3e120 nospec_00f3e120 for_00f3e120 noloops_00f3e120 nof1_00783380 nof2_00783380; do r=${k#*_}; fl=$(awk -F'\t' -v r=$r '$1==r{print $2}' flags.tsv); bash cc.sh j/a/$k.cpp $L/x24/j/a/$k.obj $fl | grep -v built; bash cc.sh src/$r.cpp $L/x24/j/a/base_$r.obj $fl | grep -v built; echo "== $k"; python3 cmpo.py j/a/base_$r.obj j/a/$k.obj; done
echo MARKSDONE

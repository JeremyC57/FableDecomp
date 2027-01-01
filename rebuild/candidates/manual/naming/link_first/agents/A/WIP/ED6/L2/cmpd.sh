# cmpd.sh DIR BASE : compile, landed, diffobj
cd $S/lanes/ED2/n1; rm -rf $1/on; bash $S/keep/ED6/L1/tc.sh $1 | tail -2; grep " error" $1/log | head | cut -c1-250; python3 $S/keep/ED6/L1/landed.py $1 | cut -c1-130; python3 $S/keep/ED6/L2/diffobj.py $1/on/obj $2/on/obj $1/rows | cut -c1-200

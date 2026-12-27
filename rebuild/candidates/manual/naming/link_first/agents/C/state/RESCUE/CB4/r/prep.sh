# prep.sh KIT...: rows file, namesync, patches, both name checks
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; source $L/cb.sh
for K in "$@"; do cp $L/in/$K/rows.txt $L/r/$K.rows; echo "##### $K"; python3 $L/tools/claimed.py $L/r/$K.rows; python3 $L/tools/namesync.py $K; bash $L/tools/mkp2.sh $K; python3 $L/tools/pdbdir.py $K; python3 $L/tools/sigall.py $K; python3 $L/tools/headline.py $K; done; echo PREPDONE

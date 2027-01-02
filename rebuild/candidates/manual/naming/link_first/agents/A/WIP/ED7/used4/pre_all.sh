. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=$L/kit_C_USED_4; cd $K; export PYTHONPATH=$KEEP:$S/oc/pyemu:$K; rm -f equiv.txt
python3 reach.py | tail -1; bash equiv_all.sh; cd $K
python3 final.py > log/object.txt 2>&1; echo "object: $(grep -c '^== ' log/object.txt) files, $(grep -c 'self EQ' log/object.txt) self EQ"; grep "self\|^==" log/object.txt | grep -v "self EQ" | cut -c1-150
python3 home_report.py $K; bash prebuild.sh 2>&1 | cut -c1-420; echo PREALL DONE

S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_ONEFILE_1
python3 $L/tools/objdis.py $L/r/P148/00b52dd0.home.obj '^\?ClipBoxToLand' > $L/tmp/hh
while read n t; do rm -f $R/v/$n.obj; bash $R/w.sh $n $n | grep err; [ -f $R/v/$n.obj ] && { python3 $L/tools/objdis.py $R/v/$n.obj '^\?ClipBoxToLand' > $L/tmp/dd; echo "$n $t $(head -1 $L/tmp/dd | awk '{print $NF}') $(diff $L/tmp/dd $L/tmp/hh | grep -c '^[<>]')"; }; done

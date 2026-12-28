# hv.sh SRC VARIANT..  (variant folders under v/hv stand before inc)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_ONEFILE_1; x=$1; shift
python3 $L/tools/objdis.py $L/r/P148/00b52dd0.home.obj '^\?ClipBoxToLand' > $L/tmp/hh; cp $R/inc/engine/CEngineMap.h $R/v/hdr_keep.h
for k in "$@"; do cp $R/v/hv/$k/engine/CEngineMap.h $R/inc/engine/CEngineMap.h; rm -f $R/v/h_$k.obj; bash $R/w.sh $x h_$k | grep err; [ -f $R/v/h_$k.obj ] && { python3 $L/tools/objdis.py $R/v/h_$k.obj '^\?ClipBoxToLand' > $L/tmp/dd; echo "$k $(head -1 $L/tmp/dd | awk '{print $NF}') $(diff $L/tmp/dd $L/tmp/hh | grep -c '^[<>]') $(python3 $L/tools/csz.py $R/v/h_$k.obj 'PeekLand|MapHas' | awk '{printf "%s ",$1}')"; }; done; cp $R/v/hdr_keep.h $R/inc/engine/CEngineMap.h

#!/bin/bash
# try.sh SRC ADDR [diff] : grade one source against p9_pb1/proot; passes the row's `// Flags:` line to one.py (LF8 note: the LF7 try.sh ignored it)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_pb1.env; export FABLE_ROOT=$S/p9_pb1/proot
src=$(realpath $1) a=$2; w=$S/p9_pb1/try/$(basename $src .cpp); rm -rf $w; mkdir -p $w; cd $FABLE_ROOT
leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $src); fl=$(grep -m1 -oP '^//\s*Flags:\s*\K.*' $src)
# own process group, killed whole on timeout (wine cl.exe children otherwise orphan and keep a core; coordinator 12-21)
setsid nice -n 10 python3 -I -B $LT/pk_all/one.py $src $a $w $fl > $w/out 2>&1 & pg=$!
for ((i=0;i<${TRY_TIMEOUT:-300};i++)); do kill -0 $pg 2>/dev/null || break; sleep 1; done
if kill -0 $pg 2>/dev/null; then kill -KILL -- -$pg 2>/dev/null; sleep 1; for c in $(pgrep -f "try.$(basename $src .cpp).$a"); do kill -KILL $c 2>/dev/null; done; echo "grade TIMEOUT (probe failed)" >> $w/out; fi
r=$(cat $w/out)
echo "$(basename $src) $(echo "$r" | grep -m1 '^grade\|rror' | cut -c1-200)"
[ "$3" = diff ] && S=$S python3 $S/p9_lf15/tools/odiff.py $w/$a.obj $a "$leaf"
grep -E '^\s+(NEQ|MISSING)' $w/out | head -5

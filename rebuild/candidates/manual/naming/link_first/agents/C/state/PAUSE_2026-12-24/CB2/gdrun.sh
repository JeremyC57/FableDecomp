. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/n.sh; cd $L/t; python3 $L/gd.py "$@" | grep -v MISSING
for v in "$@"; do python3 $L/dcmp.py $L/gdcmp/$v.o '?GetGroupDifference@COptimisedVertex@QuadricOptimiserInternals@@QBEMABV12@@Z' 0x00AC7FF0 381 > $L/gdcmp/$v.txt 2>&1; echo "$v $(grep -c '^[-+]' $L/gdcmp/$v.txt)"; done

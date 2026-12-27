L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4
while kill -0 18668 2>/dev/null; do sleep 5; done
cp $L/in/C_CALLERNAMES_5/hdr/*.h $L/q/engine/; bash $L/r/qa.sh C_CALLERNAMES_5 $L/in/C_CALLERNAMES_5/rows.txt; rm -f $L/q/engine/*; echo QCDONE

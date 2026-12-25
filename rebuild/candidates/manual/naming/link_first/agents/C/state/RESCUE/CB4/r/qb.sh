L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4
while kill -0 19212 2>/dev/null; do sleep 10; done
bash $L/r/qa.sh C_ALLOC_3 $L/r/a_3c.rows add
cp $L/in/C_KEYCAM_1/hdr/*.h $L/q/engine/
bash $L/r/qa.sh C_KEYCAM_1 $L/r/key.rows
rm -f $L/q/engine/*

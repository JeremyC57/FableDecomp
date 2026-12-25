# fd.sh OBJ ADDR LEN REGEX : normalised diff of Fable.exe against an object's function
. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e_g.sh; export FABLE_EXE; n(){ sed 1d | sed 's/^ *[0-9a-f]* *//; s/0x[0-9a-f]\{6,\}/X/g; s/ ; .*//; s/^\(call\|j[a-z]*\) .*/\1/; s/ *$//; s/\[0\]/[X]/; s/push 0$/push X/; s/, 0$/, X/' ; }
diff <(python3 $L/tools/disas.py $2:$3 | n) <(python3 $L/tools/objdis.py $1 "$4" | n)

# fin.sh KIT BASE GROUPTEXT NOTES LEFTTEXT: README again with notes, search section, covered lines, DIFF_KINDS; LEFT lines for other BAD tables
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/t.sh; cd $W; K=$1
[ -n "$5" ] && python3 $L/tools/vtsay.py $K left "$5" | tail -1
python3 $L/tools/readme_tab.py $K $2 "$3" $4 && python3 $L/tools/srch.py $K | tail -1 && python3 $L/tools/cover.py $K $2 readme | tail -1 && python3 $L/tools/kinds.py $K $2
python3 $L/tools/small.py $K $2 readme | tail -1

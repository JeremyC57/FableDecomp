. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; export S L; cd $S/wt_cb2_h
for v in "$@"; do echo "== $v"; python3 $L/tools/csz.py $S/tmp1/mv/o/uv/$v/x.obj 2>&1 | cut -c1-200; done

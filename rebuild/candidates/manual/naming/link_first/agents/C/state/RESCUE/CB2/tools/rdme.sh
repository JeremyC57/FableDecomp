# rdme.sh KIT : README again after a change of rd.py, then the hash list
. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e_g.sh; export L FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; K=$1; cd $L/r/$K
[ -f mkreadme.py ] || { echo "RDME STOP $K: no mkreadme.py, the README would have no text"; exit 1; }   # C_TESTS_2, 2026-12-27
python3 mkreadme.py | tail -2 | cut -c1-200; python3 $L/tools/rkreadme.py $K | tail -1 | cut -c1-200
for x in fillchk landadd selins after_note extrarows slotline; do python3 $L/tools/$x.py $K 2>&1 | grep -v "^OTHER\|^NONAME" | tail -2 | cut -c1-250; done; bash $L/tools/hashes.sh $K | tail -2

# avail.sh LIST: rows/headers of LIST against unclaimed.py and A's editor lists (origin/FullDecomp-C)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1
python3 $S/research/unclaimed.py $1; E=rebuild/candidates/manual/naming/link_first/name_risk/research/editors
for f in ROWS HEADERS; do git -C $W show origin/FullDecomp-C:$E/$f.tsv | grep -iwFf <(tr -s ' \t' '\n' < $1 | sed 's/^0x//' | grep .) | cut -c1-200; done

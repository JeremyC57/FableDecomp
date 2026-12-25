# hclaim.sh KIT...: newest claim line of each header of in/KIT/hdr, over the three branches (exact file name)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; cd $S/wt_cb4_t
for b in FullDecomp FullDecomp-B FullDecomp-C; do git show origin/$b:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv; done > $L/hcl.txt
for k in "$@"; do for h in $(ls $L/in/$k/hdr); do l=$(grep "engine/$h\b" $L/hcl.txt | sort -s -k1,1 | awk -F'\t' '{print $1,$2,$4,$5}' | sort -u | tail -3 | cut -c1-100 | tr '\n' '|'); echo "$k $h ${l:-NONE}"; done; done

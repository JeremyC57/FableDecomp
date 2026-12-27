# selfnames.sh : lanes/CB2/tmp/selfnames.tsv = address<TAB>symbol of rebuild/oracles/self_symbols.tsv at origin/FullDecomp-C (the list research/gs/selfnames.tsv was lost with the restart, 2026-12-27)
S=/tmp/claude-0/s/912842151751/scratchpad; O=$S/lanes/CB2/tmp/selfnames.tsv
git -C $S/wt_cb2_g show origin/FullDecomp-C:rebuild/oracles/self_symbols.tsv | awk -F'\t' 'NR>1 && $2!=""{print $1"\t"$2}' > $O.n && [ $(wc -l < $O.n) -gt 10000 ] && mv $O.n $O || { echo "SELFNAMES failed"; exit 1; }

# chain_caf.sh: chain.sh for C_CAFILE_1 in wt_cb4, with one LOCAL throwaway commit on top of the base (main, 2026-12-23): the binding ??1CAFile goes to 0x00401620, so that the build
# grades the copies of that name against the 5 bytes there. Never pushed, dropped afterwards. The new row's own files are added by newrow.py.
export CBW=""; source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/t.sh; cd $W; K=C_CAFILE_1; git checkout -q -- .; git checkout -q --detach origin/FullDecomp; B=$(git rev-parse --short=10 HEAD); echo "$K base $B" 
python3 - <<'P'
p='rebuild/oracles/reloc_bindings.tsv'; t=open(p,newline='').read(); a='??1CAFile@@UAE@XZ\t0099a300\t0049dd50\n'; assert t.count(a)==1; open(p,'w',newline='').write(t.replace(a,'??1CAFile@@UAE@XZ\t00401620\t0049dd50\n'))
P
git commit -q -am "local throwaway: ??1CAFile bound to 0x00401620 for the build of C_CAFILE_1 (never pushed)"; echo "throwaway $(git rev-parse --short=10 HEAD) in $W"
bash $L/tools/bg.sh $K; tail -3 $L/$K.build.log; tail -5 $L/$K.step6.txt; [ -s $L/b/$K/VT_ACCEPT.tsv ] && python3 $L/tools/vtsay.py $K
cd $W; git checkout -q -- rebuild; git clean -fdq rebuild; echo $B > $L/$K.base; tail -3 $L/$K.build.log; echo "CAFBUILT $B"

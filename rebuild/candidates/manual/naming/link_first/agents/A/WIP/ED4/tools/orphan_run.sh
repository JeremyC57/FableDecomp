# orphan_run.sh KIT KEEPFOLDER : gate step 3d with the repository's orphan_check.py on this worktree with the kit's edits and tables applied; private copy of the symbol cache; tree restored afterwards
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env; export GATE_JOBS=1 ORPHAN_JOBS=1; cd "$W" || exit 1; K=$KITS/$1; E=$KEEP/$2; T=tools/decomp_pipeline/linux_lane/lane_tools; O=$(mktemp -d "$L/orphan_$1.XXXXXX"); bash $L/tools/restore.sh
export ORPHAN_CACHE=$L/orphan_cache_own; mkdir -p "$ORPHAN_CACHE"; cp -ru $S/orphan_cache/. "$ORPHAN_CACHE/"
git show HEAD:rebuild/oracles/self_symbols.tsv > "$O/self.tsv"; git show HEAD:rebuild/oracles/reloc_bindings.tsv > "$O/bind.tsv"
git apply $E/edits.patch || exit 1; [ -s $E/CATALOG_EDITS.tsv ] && python3 $L/tools/cat_apply.py $E/CATALOG_EDITS.tsv
FABLE_ROOT="$W" python3 $T/naming_batch/apply_table.py $K/TABLE_CHANGES.tsv | tail -1
python3 - "$K" <<'P'
import sys
s={l.split('\t')[0]:l.rstrip('\n') for l in open(sys.argv[1]+'/SELF_SYMBOLS.tsv') if l.strip()}; p='rebuild/oracles/self_symbols.tsv'; L=open(p).read().rstrip('\n').split('\n'); n=len(L); L=[s.pop(l.split('\t')[0]) if l.split('\t')[0] in s else l for l in L]+list(s.values()); open(p,'w').write('\n'.join(L)+'\n'); print('self lines applied; new',len(L)-n)
P
nice -n 10 python3 $T/coordinator/kit/orphan_check.py $K "$O" "$O/self.tsv" "$O/bind.tsv" $(cat $K/rows.txt) 2>&1 | tail -8 | cut -c1-400; echo "orphan_check rc ${PIPESTATUS[0]}"; wc -l "$O/ORPHANS.tsv"; bash $L/tools/restore.sh; echo "## END"

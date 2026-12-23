#!/bin/bash
# tabs.sh KIT : put the kit's source files (stage) and its reloc_bindings / self_symbols changes into the worktree, as land_check.sh steps 2 and 3 do, so that strict.sh reads the tables of the landing (a kit that swaps two names fails on HEAD's table). Undo with restore.sh
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED1.env; cd $W; K=$KITS/$1; T=tools/decomp_pipeline/linux_lane/lane_tools
tail -n +2 $K/FILES.tsv | while IFS=$'\t' read -r p r; do cp "$K/stage/$p" "$p"; done
python3 - $K/TABLE_CHANGES.tsv $L/tabs_$1.tsv <<'P'
import re,sys
N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); have={(N(l.split('\t')[0]),l.split('\t')[1]) for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:] if '\t' in l}
X=open(sys.argv[1]).read().splitlines(); k=[X[0]]+[l for l in X[1:] if l.strip() and not (l.split('\t')[0]=='add' and (N(l.split('\t')[1]),l.split('\t')[2].lower()) in have)]
open(sys.argv[2],'w').write('\n'.join(k)+'\n')
P
python3 $T/naming_batch/apply_table.py $L/tabs_$1.tsv 2>&1 | tail -1
python3 - $K/SELF_SYMBOLS.tsv <<'P'
import sys
p='rebuild/oracles/self_symbols.tsv'; new={l.split('\t')[0]:l for l in open(sys.argv[1]).read().split('\n') if l.strip()}; t=open(p,encoding='utf-8').read().rstrip('\n').split('\n'); have={l.split('\t')[0] for l in t}
open(p,'w',encoding='utf-8').write('\n'.join([new.get(l.split('\t')[0],l) for l in t]+[l for a,l in new.items() if a not in have])+'\n'); print('self lines',len(new))
P

# oldsym.sh KIT: the gate's own census (orphan_check.py --symbols, only reports) of the old self names that the kit removes, on the tree as it stands, before the kit is built
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; source $L/cb.sh; W=$S/wt_cb4_t; cd $W; K=$1; O=$L/osym_$K; mkdir -p $O
python3 - $K > $O/syms.txt <<'P'
import sys,collections
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; k=sys.argv[1]
S=collections.defaultdict(list)
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t'); S[c[0]].append(c[1])
N=dict(l.strip().split('=',1) for l in open(L+f'in/{k}/names.txt') if '=' in l)
keep={s for a,v in S.items() if a not in N for s in v}
for a in N:
    for s in S.get(a,()):
        if not s.startswith(N[a]) and s not in keep: print(s)
P
git show HEAD:rebuild/oracles/self_symbols.tsv > $O/s.tsv; git show HEAD:rebuild/oracles/reloc_bindings.tsv > $O/b.tsv
ORPHAN_JOBS=1 nice -n 12 python3 $LT/coordinator/kit/orphan_check.py --symbols $O/syms.txt $K $O $O/s.tsv $O/b.tsv $(cat $L/in/$K/rows.txt) > $O/out.txt 2>&1
echo "$K symbols $(wc -l < $O/syms.txt) rc $?"; tail -1 $O/out.txt | cut -c1-250; cut -c1-260 $O/ORPHANS.tsv 2>/dev/null | tail -n +2 | head -30; rm -rf $O/orphan $O/s.tsv $O/b.tsv

"""handmiss.py KIT : own names that the built kit gives (SELF_SYMBOLS.tsv against self_symbols.tsv of the tree) and that HAND0.tsv does not have; the copy, sd7, unwind and twoname checks take the kit's names
from HAND0.tsv, so a missing line leaves a name unchecked (C_PSCTAB_1 00ae8a80, joined after HAND0.tsv was made; 2026-12-27)."""
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; sys.path.insert(0,L+'tools'); import hand0
own=hand0.own(L+'r/%s/'%K); rd=lambda p:{q[0].lower():q[1] for q in (l.rstrip('\n').split('\t') for l in open(p,errors='replace')) if len(q)>1}
old=rd('rebuild/oracles/self_symbols.tsv'); new=rd(S+'codex_review/kits/%s/SELF_SYMBOLS.tsv'%K)
m=[a for a,n in sorted(new.items()) if a in old and old[a]!=n and own.get(a,('',''))[1]!=n]; w=[a for a,(o,n) in own.items() if a in new and new[a]!=n]
print('HANDMISS',K,'rows without a HEAD self line',sum(a not in old for a in new),'renamed',sum(a in old and old[a]!=n for a,n in new.items()),'missing in HAND0',m,'other name there',w,'-> OK' if not m and not w else '-> STOP')

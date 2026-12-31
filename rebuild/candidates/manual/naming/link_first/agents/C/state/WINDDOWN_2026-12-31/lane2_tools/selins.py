# selins.py KIT : r/KIT/selchange.txt into the Checks of the README (stage and extra), once
import sys,re,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; s=open(S+'lanes/CB2/r/%s/selchange.txt'%K).read()
for p in (S+'codex_review/kits/%s/README.md'%K,S+'lanes/CB2/extra/%s/README.md'%K):
    if not os.path.exists(p): print('no',p); continue
    t=open(p).read(); t=re.sub(r'- \*\*Selection change \(step 7d\)\.\*\*[^\n]*\n','',t); m=re.search(r"- (?:Pre-check with all steps |The builder's check \()[^\n]*\n",t)   # 2026-12-30: the LAND_BUILDER run has the second form
    if not m: print('FIN STOP no place for the selection line',p); continue
    open(p,'w').write(t[:m.end()]+s+t[m.end():]); print('selection line in',p.split('/')[-2])

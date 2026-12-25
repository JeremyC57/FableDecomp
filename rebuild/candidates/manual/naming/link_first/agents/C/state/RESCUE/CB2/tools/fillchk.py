# fillchk.py KIT : puts r/KIT/chk/checks.txt in the place of CHECKS? in extra/KIT/README.md and copies the README into the kit
import sys,shutil
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; p=S+'lanes/CB2/extra/%s/README.md'%K; t=open(p).read(); assert t.count('\nCHECKS?\n')==1
t=t.replace('\nCHECKS?\n','\n'+open(S+'lanes/CB2/r/%s/chk/checks.txt'%K).read().strip()+'\n'); open(p,'w').write(t); shutil.copy(p,S+'codex_review/kits/%s/README.md'%K)
import re; print(len(t),'open marks',re.findall(r'\b[A-Z]+\?(?=\s|$)|TODO|PLACEHOLDER|scratchpad',t))

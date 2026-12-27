# landadd.py KIT : lines of r/KIT/landing.txt go under "## Landing" of the README, behind the Body line (once)
import sys,os,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; f=S+f'lanes/CB2/r/{K}/landing.txt'
if os.path.exists(f):
    p=S+f'codex_review/kits/{K}/README.md'; t=open(p,encoding='utf-8').read(); x=[l.strip() for l in open(f,encoding='utf-8') if l.strip()]
    i=t.index('## Landing'); m=re.compile(r'^- Body: .*\n',re.M).search(t,i); assert m
    n=''.join('- '+l+'\n' for l in x if l not in t); open(p,'w',encoding='utf-8').write(t[:m.end()]+n+t[m.end():]); print('LANDADD',K,len(x),'lines')

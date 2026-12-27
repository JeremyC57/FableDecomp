"""realdiff.py KIT OUT : DIFF/COMPILE lines of a grouped trial, without the thin rows (their parent stood in another group, so they were read against HEAD's parent)"""
import sys,re
K,O=sys.argv[1:]; R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/'%K; n=0
for l in open(R+O):
    m=re.match(r'([0-9a-f]{8}) (DIFF|COMPILE)',l)
    if not m: continue
    c=[x for x in open(R+'e/%s.cpp'%m[1],encoding='latin-1') if x.strip() and not x.startswith('//')]
    if len(c)==1 and '../src/compiled/' in c[0]: n+=1; print('  thin',m[1],c[0][-13:-6]); continue
    print(l[:300].rstrip())
print('thin rows left out',n,'EQUAL',sum(' EQUAL ' in l[:20] for l in open(R+O)))

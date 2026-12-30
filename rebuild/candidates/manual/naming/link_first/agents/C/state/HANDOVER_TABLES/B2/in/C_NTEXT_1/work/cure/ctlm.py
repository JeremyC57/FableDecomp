"""ctlm.py LOG..: logs/controls.txt from the control logs; the reasons of the old file and of why_new.txt (ROW<TAB>text) go to rows whose unnoticed places are the same or have a new reason"""
import re,sys
def rd(p):
    R={}; r=None
    for l in open(p):
        m=re.match(r'([0-9a-f]{8}) .*without',l)
        if m: r=m[1]; R[r]=[l.rstrip('\n')]
        elif l.strip() and re.match(r'0057a5a5|0x0057',l): R.setdefault('_',[]).append(l.rstrip('\n'))
        elif r and l.startswith('    '): R[r].append(l.rstrip('\n'))
        elif l.strip() and not l.startswith(('bad','CTL')): R.setdefault('_',[]).append(l.rstrip('\n'))
    return R
old=rd('cure/controls.old'); new={}
for p in sys.argv[1:]: new.update({k:v for k,v in rd(p).items() if k!='_'})
import os
W=dict(l.rstrip('\n').split('\t',1) for l in open('cure/why_new.txt') if '\t' in l) if os.path.exists('cure/why_new.txt') else {}
out=[]; pl=no=0; miss=[]
rows=sorted(set(new)|{r for r in old if r!='_'})
for r in rows:
    n=new.get(r) or old[r]; e=[x for x in n if 'errors' in x]; why=[x for x in old.get(r,[]) if 'why:' in x]; u=lambda L:[re.findall(r"'([^']*)'",x) for x in L if 'errors' in x]
    if r in new:
        n=[x for x in n if 'why:' not in x]
        if u(n) and u(n)[0]:
            if r in W: n+=['    why: '+W[r]]
            elif u(old.get(r,[]))==u(n) and why: n+=why
            elif why and set(u(n)[0])<set(u(old[r])[0]): n+=why; miss.append((r,'fewer than before',u(n)[0],why))
            else: miss.append((r,'NEW',u(n)[0],why))
    for x in e: a,b=map(int,re.search(r'errors (\d+) noticed (\d+)',x).groups()); pl+=a; no+=b
    if r in new and ' PASS' not in n[0]: miss.append((r,n[0]))
    out+=n
print('rows',len(rows),'planted',pl,'noticed',no,'rows with unnoticed',sum("['" in x for x in out)); [print(*m) for m in miss]
if '--write' in sys.argv or 1: open('cure/controls.txt','w').write('\n'.join(out+old.get('_',[]))+'\n')

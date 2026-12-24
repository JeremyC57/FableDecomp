"""prefresh.py PATCH FILE..: replace (or add) the section of FILE in PATCH by the diff trial base -> trial tree snapshot now; run from an n.sh shell"""
import re,os,subprocess,sys
L=os.environ['L']; p=sys.argv[1]; t=open(p,newline='',encoding='latin-1').read(); q=[s for s in re.split(r'(?m)^(?=diff --git )',t) if s]
subprocess.run(['bash',L+'/tools/snap.sh','refresh'],check=True); X=open(L+'/snaps.txt').read().split()[-1]
for h in sys.argv[2:]:
    new=subprocess.run(['git','diff','--no-ext-diff','--binary','374f25a109',X,'--',h],capture_output=True).stdout.decode('latin-1'); assert new,h
    n=[i for i,s in enumerate(q) if s.startswith('diff --git a/'+h+' ')]
    if n: q[n[0]]=new; print('replaced',h)
    else: q.append(new); print('added',h)
open(p,'w',newline='',encoding='latin-1').write(''.join(q))

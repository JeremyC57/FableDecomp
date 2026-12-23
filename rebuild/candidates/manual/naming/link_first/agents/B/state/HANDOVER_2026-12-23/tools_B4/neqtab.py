"""neqtab.py KDIR : every copy of the new objects that differs from its home, with use and HEAD's state (for the README)"""
import sys,re
def neq(p):
    r={}
    try: t=open(p).read()
    except OSError: return None
    for l in t.split('\n'):
        if re.match(r'\s+NEQ\s',l): q=l.split(); r[(q[2],q[-1])]='reach=y' in l or 'leaf=y' in l
    return r
K=sys.argv[1]; U={}
for a in open(K+'/rows.txt').read().split():
    n=neq('k10/f/%s/out'%a) or {}; h=neq('k10/g/%s_h/out'%a) or {}
    for (t,s),u in sorted(n.items()): U.setdefault((t,s),[]).append((a,'used' if u else 'unused','HEAD '+('used' if h[t,s] else 'unused') if (t,s) in h else 'NEW'))
import subprocess
for (t,s),v in sorted(U.items()):
    d=subprocess.run(['llvm-undname',s],capture_output=True,text=True).stdout.strip().split('\n')[-1]; print(t,d[:120],'|',' ; '.join(' '.join(x) for x in v))

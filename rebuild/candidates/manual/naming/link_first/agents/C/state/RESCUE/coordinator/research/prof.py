import os,time,re,collections
HZ=os.sysconf('SC_CLK_TCK'); seen={}; tot=collections.Counter(); cnt=collections.Counter()
def nm(a):
    a=[x for x in a if x]
    if not a: return 'kernel'
    b=os.path.basename(a[0].replace('\\','/'))
    if b.startswith('python'):
        s=[x for x in a[1:] if x.endswith('.py')]; return 'py:'+(os.path.basename(s[0]) if s else '-c')
    if b=='git': return 'git '+' '.join(x for x in a[1:3] if not x.startswith('/'))[:24]
    if b=='bash' and len(a)>1: return 'bash'
    return b
t0=time.time()
def cpu(p):
    f=open(f'/proc/{p}/stat').read().rsplit(')',1)[1].split(); return int(f[11])+int(f[12]), f[19]
first=True
while time.time()-t0<50:
    for p in os.listdir('/proc'):
        if not p.isdigit(): continue
        try:
            c,st=cpu(p); k=(p,st); n=nm(open(f'/proc/{p}/cmdline').read().split('\0'))
        except Exception: continue
        old=seen.get(k)
        if old is None:
            cnt[n]+=1
            if not first: tot[n]+=c
        else: tot[n]+=c-old
        seen[k]=c
    first=False; time.sleep(0.05)
T=time.time()-t0; s=sum(tot.values())/HZ
print(f'{T:.0f}s, cpu seen {s:.0f}s of {4*T:.0f}s')
for n,c in tot.most_common(18): print(f'{c/HZ/T/4*100:5.1f}%  n={cnt[n]:5d}  {n}')

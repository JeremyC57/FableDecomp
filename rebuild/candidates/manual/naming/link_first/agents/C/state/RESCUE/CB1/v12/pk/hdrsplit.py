import os,re,subprocess
L=os.environ['L'];S=os.environ['S'];W=os.environ['W'];T=S+'/r2/R1/tree/rebuild/include/';O=L+'/claims_libpk/'
H=set(open(L+'/pm/r1h').read().split())
files=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
fn={re.search(r'_([0-9a-f]{8})\.cpp$',f)[1]:f for f in files if re.search(r'_([0-9a-f]{8})\.cpp$',f)}
P=open(S+'/r2/R1/patches/R1_HEADERS_1.patch',encoding='latin-1').read()
import functools
def txt(p):
    try: return open(p,encoding='latin-1').read()
    except OSError: return ''
def path(i):
    for b in (T,W+'/rebuild/include/'):
        if os.path.exists(b+i): return b+i
def reach(r):
    seen=set(); st=[(S+'/r2/R1/tree/'+fn[r]) if os.path.exists(S+'/r2/R1/tree/'+fn[r]) else W+'/'+fn[r]]; hs=set()
    while st:
        f=st.pop()
        for i in re.findall(r'^\s*#\s*include\s+"([^"]+)"',txt(f),re.M):
            j=os.path.normpath(i)
            if j.startswith('..'):
                q=os.path.normpath(os.path.join(os.path.dirname(f),i)); 
                if q not in seen and os.path.exists(q): seen.add(q); st.append(q)
                continue
            if j in seen: continue
            seen.add(j); p=path(j)
            if p: hs.add(j); st.append(p)
    return hs
done=set()
for k in ('C_ATMOS_1','C_EVENT_LISTS_1','C_BANK_CLASS_1'):
    t=txt(L+'/k/%s.patch'%k); print(k,'headers',len(set(re.findall(r'^\+\+\+ b/rebuild/include/(\S+)',t,re.M))))
for k in ('R1_HEADERS_1','C_PKTABLES_1','C_PKTABLES_2','C_PKTABLES_3'):
    rs=open(O+k+'.rows').read().split(); h=set(); miss=[r for r in rs if r not in fn]
    for r in rs:
        if r in fn: h|=reach(r)&H
    n=sorted(h-done); done|=h; open(O+k+'.headers','w').write('\n'.join(n)+'\n'); print(k,'rows',len(rs),'no source',len(miss),'headers first used',len(n),'of',len(h))
print('not used by these kits',len(H-done),sorted(H-done))

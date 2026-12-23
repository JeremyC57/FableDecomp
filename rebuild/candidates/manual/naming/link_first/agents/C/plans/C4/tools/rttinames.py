"""rttinames.py: independent check of every destructor name (??_G / ??1) decided: the class must be the RTTI class of a retail vtable that holds the function, or of the ??_G that calls it.
A base class destructor called by derived ??_G functions shows up as `other class` and is read by hand."""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
import pusers
X=Exe(); D={r['home']:r for r in tsv(T+'/tmp/decide.tsv')}; st={r['address']:r['symbol'] for r in tsv(W+'/rebuild/oracles/self_symbols.tsv')}
def rtti(v):
    try:
        c=X.u32(v-4); t=X.u32(c+12); o=t+8-0x400000; s=X.b[o:X.b.index(b'\0',o)].decode('latin1'); return s if s.startswith('.?A') else ''
    except Exception: return ''
def vts(a):
    r=set(); p=struct.pack('<I',a); i=X.b.find(p,0xe20000)
    while i>=0:
        for k in range(200):
            q=rtti(i+0x400000-4*k)
            if q: r.add(q); break
        i=X.b.find(p,i+1)
    return r
if __name__=='__main__':
    c=pusers.callers_of([h for h in D if D[h]['N'].startswith('??1') and '?$' not in D[h]['N']]); good=0; bad=[]; no=[]
    for h,r in sorted(D.items()):
        m=re.match(r'\?\?(_G|1)([A-Za-z]\w*(?:@\w+)*|\?\$CEngineDynamic3DResource@V\w+@@\$02)@@',r['N'])
        if not m: continue
        t=vts(int(h,16))
        if m[1]=='1':
            for a in c.get(h,()):
                if a[0]!='?' and re.search(r'eleting|_G|_E',st.get(a,'')+D.get(a,{}).get('N','')): t|=vts(int(a,16))
        if not t: no.append(h)
        elif any(q[4:-2]==m[2] for q in t): good+=1
        else: bad.append((h,r['dir'],r['N'][:80],sorted(t)[:3]))
    print('class confirmed by a retail vtable',good,'; no table',len(no),no,'; other class',len(bad)); [print(b) for b in bad]

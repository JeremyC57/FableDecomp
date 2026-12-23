"""incl.py HEADER..: catalogued rows whose text includes the header, directly or through other headers (read from the #include lines, macros not evaluated)."""
import sys,os,re,collections
sys.dont_write_bytecode=True; sys.path[:0]=[os.path.dirname(os.path.abspath(__file__))]
import ov
I=ov.W+'/rebuild/include'; up=collections.defaultdict(set); own={}
RX=re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]',re.M)
def norm(d,x):
    for b in (I,d):
        p=os.path.normpath(os.path.join(b,x))
        if os.path.exists(p): return p
for b in (I,ov.W+'/rebuild/src/compiled'):
    for r,_,fs in os.walk(b):
        for f in fs:
            if f.endswith(('.h','.cpp','.inl','.hpp')):
                p=os.path.join(r,f)
                for x in RX.findall(open(p,encoding='latin1').read()):
                    q=norm(r,x)
                    if q: up[q].add(p)
row={os.path.normpath(ov.W+'/rebuild/src/compiled/'+v['Source']):a for a,v in ov.ent.items()}
def includers(h):
    seen=set(); st=[os.path.normpath(I+'/'+h)]; out=set()
    while st:
        p=st.pop()
        for q in up.get(p,()):
            if q in seen: continue
            seen.add(q); st.append(q)
            if q in row: out.add(row[q])
    return out
if __name__=='__main__':
    for h in sys.argv[1:]: s=includers(h); print(h,len(s),*sorted(s)[:12])

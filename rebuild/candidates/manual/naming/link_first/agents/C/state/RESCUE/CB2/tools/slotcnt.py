# slotcnt.py FILE... : every "N slots" / "slot N" beside a table address in a comment, against the table counted in Fable.exe
import os,struct,re,sys
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
T=[(struct.unpack_from('<IIII',d,o+40*i+8),d[o+40*i:o+40*i+5]) for i in range(n)]; B=0x400000
def off(a):
    for (vs,va,rs,ro),_ in T:
        if va<=a-B<va+rs: return ro+a-B-va
def w(a):
    p=off(a); return struct.unpack_from('<I',d,p)[0] if p else None
def code(a): return any(nm==b'.text' and va<=a-B<va+vs for (vs,va,rs,ro),nm in T)
def iscol(a):
    x=w(a); 
    if not x or off(x) is None: return False
    return w(x)==0 and (w(x+12) or 0)>0 and off(w(x+12) or 0) is not None and d[off(w(x+12))+8:off(w(x+12))+11]==b'.?A'
def count(t):
    k=0
    while w(t+4*k) and code(w(t+4*k)) and not (k and iscol(t+4*k)): k+=1
    return k
if __name__=='__main__':
    for f in sys.argv[1:]:
        t=open(f,encoding='latin-1').read().splitlines()
        for i,l in enumerate(t):
            m=re.search(r'\b(\d+|one|two)[ -]slots?\b',l)
            A=[int(x,16) for x in re.findall(r'0x(01[0-9A-Fa-f]{6})\b',' '.join(t[max(0,i-2):i+2])) if iscol(int(x,16)-4)]
            if m and A:
                c={hex(a):count(a) for a in A}; v={'one':1,'two':2}.get(m[1]) or int(m[1])
                if v not in c.values(): print('DIFF',f.split('/r/')[-1],i+1,l.strip()[:150],c)

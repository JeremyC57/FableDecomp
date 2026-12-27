"""ptrcmt.py FILE.. : comment lines that name CIntelligentPointer<T> beside a class table address: T against the RTTI name of that table in Fable.exe (window: the line and the next)."""
import re,sys,os,struct
S='/tmp/claude-0/s/912842151751/scratchpad/'; d=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
T=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(a):
    for vs,va,rs,ro in T:
        if va<=a-0x400000<va+rs: return ro+a-0x400000-va
def w(a): p=off(a); return struct.unpack_from('<I',d,p)[0] if p else 0
def rtti(a):
    p=off(w(w(a-4)+12)) if off(w(a-4) or 0) else None
    return d[p+8:d.index(b'\0',p+8)].decode('latin-1') if p else ''
b=k=0
for f in sys.argv[1:]:
    t=open(f,encoding='latin-1').read().splitlines()
    for i,l in enumerate(t):
        if '//' not in l: continue
        two=l+' '+(t[i+1] if i+1<len(t) and t[i+1].lstrip().startswith('//') else '')
        for m in re.finditer(r'CIntelligentPointer<((?:const )?)(?:class )?(\w+)( const)?>',l):
            q=re.search(r'0x(01[0-9A-Fa-f]{6})[ ,(]{1,3}$',l[:m.start()]); a=re.search(r'0x(01[0-9A-Fa-f]{6})',two[m.end():m.end()+110])
            R=[(x[0].strip(' ,('),rtti(int(x[1],16))) for x in (q,a) if x]; R=[x for x in R if x[1].startswith('.?AV?$CIntelligentPointer@')]
            if not R or m[2]=='T': continue
            k+=1; want='.?AV?$CIntelligentPointer@%sV%s@@@@'%('$$CB' if m[1] or m[3] else '',m[2])
            if want not in [x[1] for x in R]: b+=1; print('PTR',f.split('/')[-1][-16:],i+1,m[0],*R[-1])   # the table in front of the name or the one behind it: one of the two must be its own
print('ptrcmt: %d read, %d wrong'%(k,b))

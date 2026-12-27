"""align_where.py: may the section alignment of a row go from 16 to 1 although its address in Fable.exe is a multiple of 16?
size_stretch(addr): walks from the row outwards over the function starts of rebuild/manifest/functions.tsv, in both directions, until NEED starts that are
no multiple of 16 have been passed (each of them proves alignment 1, because cl writes only 1 or 16). It stops, and the answer is no, at the first place with
a filler byte (int3 / nop) before a start, and at every other multiple of 16 with an int3 before it (a function the list may not have).
twin(name): the alignment of the function's own section in FableWin.pdb and Ego_r.pdb (table PDB_CODE_ALIGN.tsv: name, FableWin, Ego_r)."""
import os,struct,bisect
NEED=10; FILL=(0xCC,0x90)
class Where:
    def __init__(s,exe,starts,table=None):
        s.d=open(exe,'rb').read(); d=s.d; pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
        s.base=struct.unpack_from('<I',d,pe+24+28)[0]
        for i in range(n):
            if d[o+40*i:o+40*i+6]==b'.text\0': vs,va,rs,rp=struct.unpack_from('<IIII',d,o+40*i+8); s.lo=s.base+va; s.hi=s.lo+vs; s.rp=rp
        s.F=[a for a in sorted(starts) if s.lo<=a<s.hi]; s.T={}
        if table:
            for l in open(table):
                q=l.rstrip('\n').split('\t')
                if len(q)>2 and q[0]!='name': s.T[q[0]]=(q[1],q[2])
    def by(s,a): return s.d[s.rp+a-s.lo]
    def side(s,a,step):
        """number of starts that prove alignment 1 passed on this side before the first filler (at most NEED), the address reached"""
        i=bisect.bisect_left(s.F,a); n=0; p=a; FS=s.F
        while n<NEED:
            j=i+step
            if not 0<=j<len(FS): return n,p
            q=FS[j]; lo,hi=(q,p) if step<0 else (p,q)
            for m in range((lo+16)&~15 if step>0 else (lo+16)&~15,hi,16):
                if m!=lo and m!=hi and s.by(m-1)==0xCC and s.by(m)!=0xCC: return n,p
            # going up, the filler stands before q; going down, before q too, but then q itself is a function on 16 and ends the run
            if s.by(q-1) in FILL: return n,p
            if q%16: n+=1
            i=j; p=q
        return n,p
    def size_stretch(s,a):
        i=bisect.bisect_left(s.F,a)
        if i>=len(s.F) or s.F[i]!=a: return None,'no function start of functions.tsv'
        if s.by(a-1) in FILL: return None,'a filler byte 0x%02X stands before it: alignment 16 is proven'%s.by(a-1)
        (dn,lo),(up,hi)=s.side(a,-1),s.side(a,1); t='%d proven align-1 starts down to 0x%08X and %d up to 0x%08X without a filler byte'%(dn,lo,up,hi)
        return (t,None) if dn>=NEED and up>=NEED else (None,t+' (%d on each side needed)'%NEED)
    def twin(s,name):
        f,e=s.T.get(name,('-','-')); t='FableWin.pdb %s, Ego_r.pdb %s'%(f,e)
        return (t,None) if '1' in (f,e) and f in('1','-') and e in('1','-') else (None,t+(' (the name is in neither)' if f==e=='-' else ''))

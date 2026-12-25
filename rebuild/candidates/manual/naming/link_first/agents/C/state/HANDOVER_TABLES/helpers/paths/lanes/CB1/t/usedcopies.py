#!/usr/bin/env python3
"""usedcopies.py [--all] OBJDIR ROW...|LIST   (env W = worktree with the kit applied or HEAD, FABLE_EXE; needs lib.py and neqx.py beside it)
Every function that OBJDIR/ROW.obj defines besides its own leaf, against Fable.exe at its home: bytes with relocated fields masked, call targets by name.
Homes: reloc_bindings.tsv; self_symbols.tsv; every slot of a class table of the object whose address is bound (read from Fable.exe). A use is a
relocation of any other code or data section, the weak ??_E of a ??_G copy included. Prints USED copies that differ (exit 1 when there is one);
--all also the unused ones, and used ??_G copies without a home. A line with NONAME in column 2: a used copy whose bytes are equal, but which calls a
name without a home (no home, so no check of the call); it does not change the exit code.
The name Fable.exe's callee is printed with is the row's own one (self_symbols.tsv, or the `// Leaf:` line of its landed source when that table has no name for it), else one bound to
the address. Names that differ only in the hash of an anonymous namespace are the same.
A home outside the image counts as a difference."""
import sys
from neqx import *
def leafname(a,d={}):
    """the name in the `// Leaf:` line of the landed source of address a; self_symbols.tsv lists only a part of the rows"""
    if a not in d:
        import glob
        d[a]=''
        for f in glob.glob(os.path.join(os.environ.get('W','.'),'rebuild/src/compiled',a[:2],a[2:4],'*_%s.cpp'%a)):
            m=re.search(r'^// Leaf:[ \t]*(\S+)',open(f,encoding='utf-8',errors='replace').read(),re.M); d[a]=m[1] if m else ''
    return d[a]
def main():
    av=[a for a in sys.argv[1:] if a!='--all']; al=len(av)<len(sys.argv)-1; D=av[0]; R=[]; bad=0
    for a in av[1:]: R+=[l.split()[0].lower().replace('0x','') for l in open(a) if l.strip() and l[0]!='#'] if os.path.isfile(a) else [a]
    t,u=bind(); own={}
    for a,n in selfs().items():
        own[a]=n
        if n[:1]=='?' and not t.get(n): t[n].add(a)
    rev={}; an=lambda n:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)   # names of every address; an(): the hash of an anonymous namespace differs from file to file
    for n,s in sorted(t.items(),key=lambda x:x[0][:1]!='?'):
        for q in s: rev.setdefault(q,[]).append(n)
    for a in R:
        o=D+'/%s.obj'%a
        if not os.path.exists(o): o=D+'/%s/%s/%s/%s.obj'%(a[:2],a[2:4],a,a)
        if not os.path.exists(o): print(a,'NOOBJ'); bad=1; continue
        S,Y=read(o); H={}
        use=lambda nm,s:[y[0] for y in Y if y[2]>0 and y[3] in(2,3) and y[2]!=s and y[0][:1]!='.' and S[y[2]][0][:6] not in('.debug',) and any(r[2]!=11 and (r[1]==nm or nm[:4]=='??_G' and r[1]=='??_E'+nm[4:]) for r in S[y[2]][2])]
        for y in Y:
            if y[0][:4]=='??_7' and y[2]>0:
                for q in t.get(y[0],[]):
                    for k,sn,ty in S[y[2]][2]:
                        if k>=y[1]: H.setdefault(sn.replace('??_E','??_G',1),set()).add('%08x'%dw(int(q,16)+k-y[1]))
        for nm,v,s,c in Y:
            if s<=0 or c!=2 or not S[s][0].startswith('.text') or nm[:1]=='.' : continue
            h=sorted(set(t.get(nm,[]))|H.get(nm,set())); U=use(nm,s)
            if a in h or own.get(a)==nm: continue
            if not h:
                if nm[:4]=='??_G' and U and al: print(a,'NOHOME',len(S[s][1])-v,'bytes USED by',U[0][:70],nm[:140])
                continue
            b=bytearray(S[s][1][v:]); res=[]
            for hh in h:
                e=rd(int(hh,16),len(b)); bb=bytearray(b); w=''
                if e is None or len(e)<len(b): res.append('DIFF home is outside the image'); continue
                e=bytearray(e)
                for k,sn,ty in S[s][2]:
                    k-=v
                    if k<0: continue
                    if ty==20:
                        x=(struct.unpack_from('<I',e,k)[0]+int(hh,16)+k+4)&0xffffffff
                        if t.get(sn) and '%08x'%x not in t[sn]: w+=' CALL %s not %08x'%(sn[:50],x)
                    bb[k:k+4]=e[k:k+4]=b'\0'*4
                d=next((i for i in range(len(b)) if bb[i]!=e[i]),None); res.append('EQ' if d is None and not w else ('DIFF at %x'%d if d is not None else 'DIFF')+w)
            if 'EQ' in res:
                if U:   # NONAME: the bytes are equal, but a call goes to a name without a home, so the EQ says nothing about that name
                    hh=h[res.index('EQ')]; done=set()
                    for k,sn,ty in S[s][2]:
                        k-=v
                        if k<0 or ty!=20 or t.get(sn) or sn in done: continue
                        done.add(sn); x=(struct.unpack_from('<I',rd(int(hh,16)+k,4))[0]+int(hh,16)+k+4)&0xffffffff
                        xs='%08x'%x; N=rev.get(xs,[]); me=own.get(xs) or leafname(xs)
                        if any(an(sn)==an(n) for n in N+[me]): continue
                        print(a,'NONAME',hh,'CALL '+sn[:140],'Fable.exe calls %s %s'%(xs,(me or (N or [''])[0])[:120]),'defined here' if any(y[0]==sn and y[2]>0 for y in Y) else 'not defined here',nm[:140],sep='\t')
                continue
            if U: bad=1
            if U or al: print(a,','.join(h),len(b),'bytes','USED by '+', '.join(x[:60] for x in U[:3]) if U else 'unused',res[0][:150],nm[:140],sep='\t')
    sys.exit(bad)
main()

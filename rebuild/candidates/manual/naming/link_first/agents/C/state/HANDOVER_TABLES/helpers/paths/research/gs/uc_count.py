#!/usr/bin/env python3
"""usedcopies.py [--all] OBJDIR ROW...|LIST   (env W = worktree with the kit applied or HEAD, FABLE_EXE; needs lib.py and neqx.py beside it)
Every function that OBJDIR/ROW.obj defines besides its own leaf, against Fable.exe at its home: bytes with relocated fields masked, call targets by name.
Homes: reloc_bindings.tsv; self_symbols.tsv; every slot of a class table of the object whose address is bound (read from Fable.exe). A use is a
relocation of any other code or data section, the weak ??_E of a ??_G copy included. Prints USED copies that differ (exit 1 when there is one);
--all also the unused ones, and used ??_G copies without a home."""
import sys,re
from neqx import *
def main():
    av=[a for a in sys.argv[1:] if a!='--all']; al=len(av)<len(sys.argv)-1; D=av[0]; R=[]; bad=0
    for a in av[1:]: R+=[l.split()[0].lower().replace('0x','') for l in open(a) if l.strip() and l[0]!='#'] if os.path.isfile(a) else [a]
    t,u=bind(); own={}
    for a,n in selfs().items():
        own[a]=n
        if n[:1]=='?' and not t.get(n): t[n].add(a)
    if os.environ.get('LEAFHOMES'):                      # homes that only the // Leaf line of the landed row names (2026-12-25)
        for l in open(os.environ['LEAFHOMES']):
            a,n=l.rstrip('\n').split('\t')
            if not t.get(n): t[n].add(a)
    if os.environ.get('KITSELF'):                        # a kit that moves a name to another address: its own SELF_SYMBOLS decide for exactly these names
        K={}; J={}
        for l in open(os.environ['KITSELF']):
            q=l.rstrip('\n').split('\t')
            if len(q)>1 and len(q[0])==8: K.setdefault(q[1],set()).add(q[0]); J[q[0]]=q[1]
        for n,A in K.items(): t[n]=set(A)|{x for x in t.get(n,()) if J.get(x,n)==n}
    if os.environ.get('KITBOOK'):                        # a kit that takes a name's table line out (TABLE_CHANGES) and books the name with a shape at another address (NOHOME_BOOK addr:): compared there
        k=os.environ['KITBOOK']; dl={q[1] for q in (l.rstrip('\n').split('\t') for l in open(k+'/TABLE_CHANGES.tsv')) if q[0]=='delete'} if os.path.exists(k+'/TABLE_CHANGES.tsv') else set()
        for l in open(k+'/NOHOME_BOOK.tsv') if os.path.exists(k+'/NOHOME_BOOK.tsv') else []:
            q=l.rstrip('\n').split('\t')
            if len(q)>1 and q[1][:5]=='addr:' and (q[0] in dl or not t.get(q[0])): t[q[0]]={q[1][5:13]}
    mk=lambda n: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n); M={}   # unnamed namespace: the digits depend on the path of the file, so such a name is looked up without them
    for n,A in t.items():
        if '?A0x' in n: M.setdefault(mk(n),set()).update(A)
    for a in R:
        o=D+'/%s.obj'%a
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
            if not h and '?A0x' in nm: h=sorted(M.get(mk(nm),()))
            if a in h or own.get(a)==nm or mk(own.get(a) or '')==mk(nm): continue
            if not h:
                if nm[:4]=='??_G' and U and al: print(a,'NOHOME',len(S[s][1])-v,'bytes USED by',U[0][:70],nm[:140])
                continue
            b=bytearray(S[s][1][v:]); res=[]
            for hh in h:
                e0=rd(int(hh,16),len(b))
                if e0 is None or len(e0)<len(b): res.append('DIFF NO SUCH ADDRESS'); continue   # counts as different, never as equal
                e=bytearray(e0); bb=bytearray(b); w=''
                for k,sn,ty in S[s][2]:
                    k-=v
                    if k<0: continue
                    if ty==20:
                        x=(struct.unpack_from('<I',e,k)[0]+int(hh,16)+k+4)&0xffffffff
                        if t.get(sn) and '%08x'%x not in t[sn]: w+=' CALL %s not %08x'%(sn[:50],x)
                    bb[k:k+4]=e[k:k+4]=b'\0'*4
                d=next((i for i in range(len(b)) if bb[i]!=e[i]),None); res.append('EQ' if d is None and not w else ('DIFF at %x'%d if d is not None else 'DIFF')+w)
            if 'EQ' in res: print('EQUAL',a,nm[:60],'USED' if U else 'unused'); continue
            if U: bad=1
            if U or al: print(a,','.join(h),len(b),'bytes','USED by '+', '.join(x[:60] for x in U[:3]) if U else 'unused',res[0][:150],nm[:140],sep='\t')
    print('READ ALL',len(R)); sys.exit(bad)   # the scripts look for this line: without it the reading broke off
main()

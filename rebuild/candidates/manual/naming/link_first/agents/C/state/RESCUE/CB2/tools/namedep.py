"""namedep.py KIT OTHER.. : names whose home gets that name (or turns pick-any) only in kit OTHER, and which the trial objects of KIT use: defined copies, references, class-table slots.
Reads r/KIT/e/*.obj, r/OTHER/new_names.tsv, extra/OTHER/HOME_CHANGE.tsv, HEAD's self_symbols and reloc_bindings (wt_coord). Prints one line per name."""
import sys,struct,os,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; H=S+'wt_coord/rebuild/oracles/'
def objsyms(p):
    b=open(p,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; oh=struct.unpack_from('<H',b,16)[0]; i=0; Y={}; sel={}
    def nm(q): return b[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0].decode('latin-1') if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0').decode('latin-1')
    while i<ny:
        o=sp+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8); Y[i]=(nm(b[o:o+8]),v,s,t,c)
        if c==3 and a and v==0 and s>0 and s not in sel: sel[s]=b[o+18+14]
        i+=1+a
    D={y[0]:sel.get(y[2],0) for y in Y.values() if y[2]>0 and y[3]==0x20}; U={y[0] for y in Y.values() if y[2]==0 and y[4] in(2,105)}; T=set()
    for y in Y.values():
        if y[2]>0 and y[0].startswith('??_7'):
            h=20+oh+40*(y[2]-1); rp=struct.unpack_from('<I',b,h+24)[0]; nr=struct.unpack_from('<H',b,h+32)[0]
            for k in range(nr): T.add(Y[struct.unpack_from('<IIH',b,rp+10*k)[1]][0].replace('??_E','??_G',1))
    return D,U,T
own={}; known=set()
for l in open(H+'self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); own[q[0]]=q[1]; known.add(q[1])
bind=set()
for l in open(H+'reloc_bindings.tsv'):
    q=l.split('\t'); bind.add((q[0],q[1])) if len(q)>1 else None
K=sys.argv[1]; Ob={os.path.basename(p)[:8]:objsyms(p) for p in sorted(glob.glob(L+'r/%s/e/*.obj'%K))}
mine={l.split()[0] for l in open(L+'r/%s/in.txt'%K)}; Ob={a:o for a,o in Ob.items() if a in mine}   # objects of rows that left the draft may still lie there
for O in sys.argv[2:]:
    n=0; seen=[]
    N={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(L+'r/%s/new_names.tsv'%O)}; P=set()
    f=L+'extra/%s/HOME_CHANGE.tsv'%O
    if os.path.exists(f): P={l.split('\t')[0] for l in open(f).read().split('\n')[1:] if l}
    for a in open(L+'r/%s/in.txt'%O).read().split():
        if a in mine: seen.append(a)
        s=N.get(a) or own.get(a)
        if not s: continue
        new=own.get(a)!=s; toany=a in P
        if not new and not toany: continue
        d=[r for r,(D,U,T) in Ob.items() if s in D]; u=[r for r,(D,U,T) in Ob.items() if s in U and s not in D]; t=[r for r,(D,U,T) in Ob.items() if s in T]
        if not(d or u or t): continue
        if not new and not d: continue
        n+=1; print(O,a,s[:90],'| NAME NEW'+('' if (s,a) not in bind else ' but bound at HEAD') if new else '| name at HEAD','| TURNS PICK-ANY' if toany else '','| copies',len(d),d[:4],'| refs',len(u),u[:4],'| slots',len(t),t[:4],'| row also in '+K if a in mine else '')
    print('NAMEDEP',K,'on',O,':',n,'names; objects read',len(Ob),'; rows in both',seen)

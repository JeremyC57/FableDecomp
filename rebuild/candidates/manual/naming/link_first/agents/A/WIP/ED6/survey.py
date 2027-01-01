"""survey.py OUT [ADDR..] : every spelling of the leftover addresses (binding table, self table, TABLE.tsv, ADDR by hand) over the full object set lp5, rows changed since then marked old: who refers to it without a body, who holds a copy,
is the copy equal to Fable.exe at that address (relocated fields masked), and does the spelling also name another address. Columns: address, spelling, other addresses of the spelling, kind (undef / copy used / copy unused / strong), size, equal, rows"""
import sys,os,re,struct,glob,collections,csv
from multiprocessing import Pool
S=os.environ['S']; K=S+'/keep/ED6/'; W=S+'/lanes/ED2/snap/'; H=re.compile(r'\?A0x[0-9a-f]{8}'); A=lambda s:H.sub('?A0x',s)
U=set(sys.argv[2:]) or {l.split('\t')[0] for l in open(K+'LEFTOVERS.tsv')}-{'address'}|{'00406880'}
T={r[0]:r for r in csv.reader(open(K+'TABLE.tsv'),delimiter='\t',quoting=3) if r}
sp=collections.defaultdict(set); at=collections.defaultdict(set)
for f,ai,si in (('reloc_bindings.tsv',1,0),('self_symbols.tsv',0,1)):
    for l in open(W+'rebuild/oracles/'+f,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[si]: at[A(q[si])].add(q[ai].lower()); (sp[q[ai].lower()].add(A(q[si])) if q[ai].lower() in U else None)
for a in U&set(T):
    for x in T[a][8].split(' || '):
        n=x.rsplit(' (',1)[0].strip()
        if n: sp[a].add(A(n))
    if T[a][4]: sp[a].add(A(T[a][4]))
who={n:a for a in U for n in sp[a]}; want=set(who)
exe=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',exe,60)[0]; o=pe+24+struct.unpack_from('<H',exe,pe+20)[0]; SC=[struct.unpack_from('<8sIIII',exe,o+40*i) for i in range(struct.unpack_from('<H',exe,pe+6)[0])]
rd=lambda v,k: next((exe[ro+v-0x400000-a:ro+v-0x400000-a+k] for _,vs,a,rs,ro in SC if a<=v-0x400000<a+rs),b'')
def one(p):
    b=open(p,'rb').read(); so,ns=struct.unpack_from('<II',b,8); st=so+18*ns; i=0; N={}; D={}
    while i<ns:
        o=so+18*i; n=b[o:o+8].rstrip(b'\0').decode('latin1') if b[o:o+4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0].decode('latin1')
        m=A(n); N[i]=m; v,s=struct.unpack_from('<Ih',b,o+8)
        if m in want: D[i]=(m,v,s,b[o+16])
        i+=1+b[o+17]
    if not D: return []
    ref=collections.defaultdict(set); R=[]; sec={}
    for s in range(struct.unpack_from('<H',b,2)[0]):
        h=20+40*s; sz,ra,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]; fl=struct.unpack_from('<I',b,h+36)[0]; sec[s+1]=(sz,ra,rp,nr,fl)
        if b[h:h+6]==b'.debug': continue
        for k in range(nr): ref[struct.unpack_from('<I',b,rp+10*k+4)[0]].add(s+1)
    sel={}
    for i in range(ns):
        pass
    a=p[-12:-4]
    for i,(m,v,s,c) in D.items():
        t=int(who[m],16)
        if s==0:
            if ref[i]: R.append((who[m],m,'undef' if c==2 else 'weak',v,'-',a))
            continue
        if s<0: continue
        sz,ra,rp,nr,fl=sec[s]; d=bytearray(b[ra+v:ra+sz]); q=0; 
        if fl&0x20:
            x=bytearray(rd(t,len(d)))
            if len(x)==len(d):
                for k in range(nr):
                    off=struct.unpack_from('<I',b,rp+10*k)[0]-v
                    for z in range(4):
                        if 0<=off+z<len(d): d[off+z]=x[off+z]=0
            eq='equal' if x==d else 'OTHER'
        else: eq='data'
        # selection of the section
        j=0; se='?'
        while j<ns:
            oo=so+18*j; 
            if struct.unpack_from('<h',b,oo+12)[0]==s and b[oo+16]==3 and b[oo+17]: se=b[oo+18+14]; break
            j+=1+b[oo+17]
        R.append((who[m],m,'copy sel%s %s'%(se if fl&0x1000 else 'PLAIN','used' if ref[i]-{s} else 'unused') if a!=who[m] else 'home sel%s'%(se if fl&0x1000 else 'PLAIN'),len(d),eq,a))
    return R
if __name__=='__main__':
    P=glob.glob(S+'/lanes/LK2/lp5/obj/*.obj'); ex=os.environ.get('NEW')
    if ex: Q={os.path.basename(p):p for p in P}; Q.update({os.path.basename(p):p for d in ex.split(':') for p in glob.glob(d+'/*.obj')}); P=list(Q.values())
    with Pool(3) as z: res=[r for x in z.imap_unordered(one,P,200) for r in x]
    G=collections.defaultdict(list)
    for a,m,k,s,e,r in res: G[a,m,k,s,e].append(r)
    with open(sys.argv[1],'w') as f:
        f.write('address\tspelling\talso names\tkind\tsize\tequal to Fable.exe\tnumber\trows\n')
        for (a,m,k,s,e),v in sorted(G.items()): f.write('\t'.join((a,m,' '.join(sorted(at[m]-{a})),k,str(s),e,str(len(v)),' '.join(sorted(v)[:400])))+'\n')
    print(len(P),'objects',len(G),'lines; spellings without any object:',sum(1 for m in want if not any(g[1]==m for g in G)))

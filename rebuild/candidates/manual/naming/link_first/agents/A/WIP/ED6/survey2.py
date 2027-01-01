"""survey2.py OUT : references of today's objects (lp5 with w/lo/hd over it) to every spelling of the leftover addresses, and where Fable.exe goes at that place. Only the row's own function counts (its section equals Fable.exe at the row's address, relocated fields masked).
Columns: address, spelling, target in Fable.exe, number, rows"""
import os,sys,glob,struct,collections
sys.argv=[sys.argv[0]]+sys.argv[1:]; src=open(os.environ['S']+'/keep/ED6/survey.py').read(); exec(src[:src.index('def one(p)')])
def two(p):
    b=open(p,'rb').read(); so,ns=struct.unpack_from('<II',b,8); st=so+18*ns; i=0; D={}; a=p[-12:-4]; base=int(a,16); out=set()
    while i<ns:
        o=so+18*i; n=b[o:o+8].rstrip(b'\0').decode('latin1') if b[o:o+4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0].decode('latin1')
        if A(n) in want: D[i]=A(n)
        i+=1+b[o+17]
    if not D: return []
    hit=set()
    for s in range(struct.unpack_from('<H',b,2)[0]):
        h=20+40*s; sz,ra,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
        if not struct.unpack_from('<I',b,h+36)[0]&0x20 or not sz: continue
        r=[struct.unpack_from('<IIH',b,rp+10*k) for k in range(nr)]; u=[x for x in r if x[1] in D]
        if not u: continue
        d=bytearray(b[ra:ra+sz]); x=bytearray(rd(base,sz)); ad=bytes(d)
        if len(x)!=sz: continue
        y=bytes(x)
        for o,_,t in r:
            for z in range(4): d[o+z]=x[o+z]=0
        if d!=x: out.add(('notown',)+tuple(sorted({D[q[1]] for q in u}))); continue
        for o,i,t in u:
            v=struct.unpack_from('<I',y,o)[0]; w=struct.unpack_from('<I',ad,o)[0]; hit.add(i)
            out.add((who[D[i]],D[i],'%08x'%((base+o+4+v)&0xffffffff if t==0x14 else (v-w)&0xffffffff),a))
    return [x for x in out if x[0]!='notown']
if __name__=='__main__':
    Q={os.path.basename(p):p for p in glob.glob(S+'/lanes/LK2/lp5/obj/*.obj')}; Q.update({os.path.basename(p):p for p in glob.glob('w/lo/hd/obj/*.obj')})
    with Pool(3) as z: res=[r for x in z.imap_unordered(two,list(Q.values()),200) for r in x]
    G=collections.defaultdict(list)
    for a,m,t,r in res: G[a,m,t].append(r)
    with open(sys.argv[1],'w') as f:
        for (a,m,t),v in sorted(G.items()): f.write('\t'.join((a,m,t,'' if a==t else 'ELSEWHERE',str(len(v)),' '.join(sorted(v)[:300])))+'\n')
    print(len(Q),'objects',len(G),'lines, goes elsewhere',sum(1 for a,m,t in G if a!=t))

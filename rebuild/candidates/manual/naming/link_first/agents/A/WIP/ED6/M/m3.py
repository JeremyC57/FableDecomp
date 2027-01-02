"""m3.py OUT [UNITLIST] : every class table (??_7) that an object defines, slot by slot and in length, against Fable.exe. OUT.slots.tsv (every slot that is not right), OUT.len.tsv, OUT.tab.pkl (who defines which table, with its state), OUT.tnum.txt
Kinds of a slot: OTHER the name belongs to another address than the slot of Fable.exe (twin = the two functions have the same code); PURE ours is __purecall, Fable.exe has a function; STUB the other way round;
NONAME the name has no address: body equal / body differs / not in the object; WHERE the slot holds no name"""
import sys; B=sys.argv[1:]; sys.argv=['x']; src=open('w/M/m1.py').read().split("if __name__=='__main__'")[0].replace("A=sys.argv[1:]; ",""); exec(src); import pickle
sys.path.insert(0,W+'tools/decomp_pipeline/crawl'); cwd=os.getcwd(); os.chdir(W); import rtti as RT_; FN=RT_._starts(); os.chdir(cwd); W4=lambda v:(lambda x:struct.unpack('<I',x)[0] if len(x)==4 else None)(rd(v,4))
TX=next(s for s in SEC if s[1]<=0x1000<s[1]+s[0] or s[1]==0x1000); lo,hi=TX[1]+0x400000,TX[1]+0x400000+TX[0]; X=rd(lo,hi-lo); ref=set()
for m in re.finditer(rb'\xc7(?:[\x00-\x03\x06\x07]|[\x40-\x43\x45-\x47].|\x44\x24.|\x04\x24|[\x80-\x83\x85-\x87]....|\x84\x24....)(?=(....))',X,re.S):
    x=struct.unpack('<I',m[1])[0]
    if x>=hi: ref.add(x)
start=set(); rtti=collections.Counter(); RN=collections.defaultdict(set)
for l in open(W+'rebuild/manifest/rtti-vtables-full.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2 and re.fullmatch('0[01][0-9a-f]{6}',p[1]):
        start.add(int(p[1],16)); rtti[p[1]]=max(rtti[p[1]],int(p[2])+1)
        if len(p)>5 and p[5].startswith('.?A'): RN['??_7'+p[5][4:]+'6B@'].add(p[1])
for n,A_ in T.items():
    if n[:4]=='??_7': start|={int(x,16) for x in A_}
ML={}
def length(a):
    if a not in ML:
        k=0
        while True:
            v=a+4*k; w=W4(v)
            if w is None or not lo<=w<hi or RT_.ends_table(w,W4(v+4) or 0,FN) or (k and (v in start or v in ref)): break
            k+=1
        ML[a]=k
    return ML[a]
PC='00bfea08'; same={}
def twin(x,y):   # the same code at two addresses of Fable.exe: 64 bytes alike, direct calls by their target
    if (x,y) not in same:
        import capstone; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
        def t(a):
            o=[]; z=int(a,16)
            for i in md.disasm(rd(z,600),z):
                o.append((i.mnemonic,i.op_str if not (i.mnemonic.startswith('j') and i.op_str.startswith('0x') and abs(int(i.op_str,16)-i.address)<600) else '%x'%(int(i.op_str,16)-z)))
                if i.mnemonic in('ret','jmp','int3') : return o
            return None
        u=t(x); same[x,y]=u is not None and u==t(y)
    return same[x,y]
L=open(B[1]).read().split() if len(B)>1 else sorted(UN); cn=collections.Counter(); TB=collections.defaultdict(list); O=['\t'.join('table unit slot kind fable_exe its_name our_name our_address name_of_table'.split())]; Q=['\t'.join('table unit slots_fable_exe slots_manifest slots_ours name_of_table'.split())]; NA=collections.defaultdict(list); t0=time.time()
for u in L:
    p=UN[u]
    if not os.path.exists(p): cn['NO OBJECT']+=1; continue
    b=open(p,'rb').read()
    if b'??_7' not in b: continue
    o=Obj(p)
    for i,(n,v,sc,c) in o.sy.items():
        if not n.startswith('??_7') or sc<=0: continue
        nm,d,R=o.sec[sc]; RR={a:i2 for a,i2,t in R}; cnt=(len(d)-v)//4; H=sorted(T.get(ah(n),())) or sorted(RN.get(n,()) if len(RN.get(n,()))==1 else ()); cn['tables in objects']+=1
        if not H: NA[ah(n)].append(u); cn['table name without an address']+=1; continue
        best=None
        for h in H:
            A0=int(h,16); bad=[]
            for s in range(cnt):
                got='%08x'%(W4(A0+4*s) or 0)
                if v+4*s not in RR: bad.append((s,'WHERE',got,'-','')); continue
                i2=RR[v+4*s]; w=o.sy[i2][0]; f=ah(w)
                if w=='__purecall': 
                    if got!=PC: bad.append((s,'PURE',got,w,PC))
                    continue
                hw=homes(f)
                if i2 in o.weak and not hw: f=ah(o.sy[o.weak[i2]][0]); hw=homes(f)
                if got in hw: continue
                if hw: bad.append((s,'STUB' if got==PC else 'OTHER twin' if any(twin(got,x) for x in hw) else 'OTHER',got,w,' '.join(hw))); continue
                if got==PC: bad.append((s,'STUB',got,w,'')); continue
                g=f if f in o.fn else ah(o.sy[o.weak[i2]][0]) if i2 in o.weak else f
                bad.append((s,'NONAME '+('body '+compare(o,g,got)[0] if g in o.fn else 'not in the object'),got,w,''))
            k=length(A0); x=(len([y for y in bad if not y[1].startswith('NONAME body equal')])+(k!=cnt),h,bad,k)
            if best is None or x[0]<best[0]: best=x
        _,h,bad,k=best; st='right' if not bad and k==cnt else 'faulty' if k!=cnt or any(y[1][:5] in('OTHER','PURE','STUB','WHERE') or y[1]=='NONAME body differs' for y in bad) else 'name only'
        if all(y[1]=='OTHER twin' or y[1].startswith('NONAME') and y[1]!='NONAME body differs' for y in bad) and k==cnt and bad: st='name only'
        TB[ah(n)].append((u,h,st)); cn['table '+st]+=1; cn['slots']+=cnt
        for s,kd,got,w,hw in bad: cn['slot '+kd]+=1; O.append('\t'.join((h,u,str(s),kd,got,LEAF.get(got,'-'),w,hw,n)))
        if k!=cnt: cn['length '+('short' if cnt<k else 'long')]+=1; Q.append('\t'.join((h,u,str(k),str(rtti[h] or ''),str(cnt),n)))
open(B[0]+'.slots.tsv','w',encoding='latin1').write('\n'.join(O)+'\n'); open(B[0]+'.len.tsv','w').write('\n'.join(Q)+'\n'); pickle.dump((dict(TB),dict(NA),cn),open(B[0]+'.tab.pkl','wb'))
with open(B[0]+'.tnum.txt','w') as f: print('%.0f s ; tables by address %d'%(time.time()-t0,len({x[1] for v in TB.values() for x in v})),'; names without an address',len(NA),file=f); [print(n,k,sep='\t',file=f) for k,n in cn.most_common()]

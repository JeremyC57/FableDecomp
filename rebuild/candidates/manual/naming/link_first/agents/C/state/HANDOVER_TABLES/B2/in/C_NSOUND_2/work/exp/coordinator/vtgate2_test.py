#!/usr/bin/env python3
"""vtgate2_test.py: deliberate mistakes for the class tables no type descriptor gives (vtgate2.py) and for vtbetter.py. Needs W (a checkout) and FABLE_EXE; writes only in a temporary folder.
The objects are made here: one section and one `??_7` symbol per table, one relocation per slot. The tables and slot names are the checkout's own."""
import os,re,shutil,struct,subprocess,sys,tempfile
HERE=os.path.dirname(os.path.abspath(__file__)); W=os.path.abspath(os.environ['W']); T=tempfile.mkdtemp(prefix='vtgt_'); n=bad=0
BT=open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace').read(); HEADT=T+'/head.tsv'; open(HEADT,'w').write(BT); ST=open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace').read()
def chk(name,ok,out):
    global n,bad
    n+=1; bad+=not ok; print(('ok   ' if ok else 'FAIL ')+name)
    if not ok: print('    '+out[-1500:].replace('\n','\n    '))
def obj(tables):
    """a COFF object with these tables, each in a section of its own: [(symbol, [slot names])]"""
    syms=[]; idx={}
    def sym(s,sec=0):
        if s not in idx: idx[s]=len(syms); syms.append((s,sec))
        return idx[s]
    for i,(t,sl) in enumerate(tables): sym(t,i+1)
    pos=20+40*len(tables); H=B=b''
    for t,sl in tables:
        rel=[(4*k,sym(s)) for k,s in enumerate(sl) if s]; data=b'\0'*4*len(sl)
        H+=struct.pack('<8sIIIIIIHHI',b'.rdata',0,0,len(data),pos,pos+len(data),0,len(rel),0,0x40300040)
        x=data+b''.join(struct.pack('<IIH',o,k,6) for o,k in rel); B+=x; pos+=len(x)
    st=sb=b''
    for s,sec in syms: sb+=struct.pack('<IIIhHBB',0,4+len(st),0,sec,0,2,0); st+=s.encode()+b'\0'
    f=T+'/t%d.obj'%n; open(f,'wb').write(struct.pack('<HHIIIHH',0x14c,len(tables),0,pos,len(syms),0,0)+H+B+sb+struct.pack('<I',4+len(st))+st); return f
def tree(edit,selfs=None):
    """a checkout whose reloc_bindings.tsv is changed by edit(text): what a kit's tables do in the gate"""
    d=T+'/w%d'%n
    def link(a,b,keep):
        os.makedirs(b)
        for x in os.listdir(a):
            if x==keep[0]:
                if len(keep)>1: link(a+'/'+x,b+'/'+x,keep[1:])
            else: os.symlink(a+'/'+x,b+'/'+x)
    link(W,d,['rebuild','oracles','reloc_bindings.tsv']); open(d+'/rebuild/oracles/reloc_bindings.tsv','w').write(edit(BT))
    if selfs: f=d+'/rebuild/oracles/self_symbols.tsv'; os.unlink(f); open(f,'w').write(selfs(ST))
    return d
def run(o,w=W,head=HEADT):
    p=subprocess.run([sys.executable,'-B',HERE+'/vtgate2.py',o],capture_output=True,text=True,env=dict(os.environ,W=w,VTG_HEAD_BINDINGS=head)); return p.stdout+p.stderr[-600:]
def good(o): return o.rstrip().endswith('GATE2 OK')
def isbad(o,why): return o.rstrip().endswith('GATE2 BAD') and why in o
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(struct.unpack_from('<H',E,pe+6)[0])]
def dw(va):
    for vs,v,rs,rp in SEC:
        if v+0x400000<=va<v+0x400000+rs: return struct.unpack_from('<I',E,rp+va-v-0x400000)[0]
NM={}
for f,s,a in (('self_symbols.tsv',1,0),('reloc_bindings.tsv',0,1)):
    for l in open(W+'/rebuild/oracles/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and (q[s].startswith('?') or q[s]=='__purecall') and '?A0x' not in q[s]: NM.setdefault(q[a].lower(),q[s])
def slots(va,k): return [NM.get('%08x'%dw(va+4*i)) for i in range(k)]
def add(sym,va): return lambda t: t.rstrip('\n')+'\n%s\t%08x\t%08x\n'%(sym,va,0x00401000)
try:
    # 1. a class without a type descriptor: CIsThingAlive, 3 slots
    A='??_7CIsThingAlive@NScript@@6B@'; AV=0x012c32f0; S=slots(AV,3); assert all(S),S
    r=run(obj([(A,S)])); chk('no descriptor, all slots right: OK, with the storing instruction',good(r) and 'BOUND 012c32f0' in r and 'stored by the instruction' in r,r)
    r=run(obj([(A,[S[0],'?Wrong@CIsThingAlive@NScript@@UBE_NXZ',S[2]])])); chk('MISTAKE a wrong slot',isbad(r,'  1 BAD '),r)
    r=run(obj([(A,[S[1],S[0],S[2]])])); chk('MISTAKE two slots exchanged',isbad(r,'  0 BAD ') and '  1 BAD ' in r,r)
    r=run(obj([(A,[S[0],None,S[2]])])); chk('MISTAKE a slot without a relocation',isbad(r,'  1 BAD '),r)
    r=run(obj([(A,S[:2])])); chk('MISTAKE a slot missing at the end',isbad(r,'RETAIL_LONGER'),r)
    r=run(obj([(A,S+['__purecall'])])); chk('MISTAKE a slot too many',isbad(r,'  3 BAD ') or isbad(r,'another table starts'),r)
    g=[i for i,s in enumerate(S) if s.startswith(('??_G','??_E'))]
    w=list(S); w[g[0]]='??_GCOther@NScript@@UAEPAXI@Z'; r=run(obj([(A,w)])); chk('MISTAKE the deleting destructor of another class',isbad(r,'  %d BAD '%g[0]),r)
    r=run(obj([('??_7CNoSuchClass@NScript@@6B@',S)])); chk('MISTAKE no binding at all',isbad(r,'no landed binding'),r)
    # 2. wrong bindings
    X='??_7CKitOnly@NScript@@6B@'
    r=run(obj([(X,S)]),tree(add(X,AV))); chk('a kit names a table HEAD has: OK, and printed with HEAD\'s names',good(r) and 'BINDING_BY_KIT 012c32f0' in r and A in r,r)
    r=run(obj([(X,S[1:])]),tree(add(X,AV+4))); chk('MISTAKE a binding into the middle of a table',isbad(r,'no table starts there') and 'only the kit binds it' in r,r)
    drop=lambda t: ''.join(l for l in t.splitlines(True) if l.split('\t')[1:2]!=['012c32f0'])
    h2=T+'/head2.tsv'; open(h2,'w').write(drop(BT)); r=run(obj([(A,S)]),W,h2); chk('MISTAKE an address only the kit knows, although slots and store are right',isbad(r,'only the kit binds it'),r)
    r=run(obj([(X,slots(0x01238c8c,79))]),tree(add(X,0x01238c8c))); chk('MISTAKE a binding to a table whose descriptor names another class',isbad(r,'names CScriptThing@@'),r)
    O=0x012beffc; r=run(obj([(A,S)]),tree(lambda t: t.replace(A+'\t012c32f0',A+'\t%08x'%O))); chk('MISTAKE the binding moved to another table without a descriptor',isbad(r,' BAD ') and 'BINDING_BY_KIT' in r,r)
    r=run(obj([(A,S)]),tree(add(A,O))); chk('MISTAKE two addresses for one name',isbad(r,'bindings differ'),r)
    r=run(obj([(A,S),(X,S)]),tree(add(X,AV))); chk('MISTAKE two tables of one object on one retail table',isbad(r,'in this object already'),r)
    e=T+'/empty.tsv'; open(e,'w').write(''); r=run(obj([(A,S)]),W,e); chk('MISTAKE HEAD\'s bindings unreadable: no verdict, not OK','GATE2' not in r,r)
    # 3. a class with several bases: the first landed one whose slots all have names and which has two or more tables with a locator
    M={}
    for l in BT.splitlines():
        q=l.split('\t'); m=re.fullmatch(r'(\?\?_7(\w+)@@)6B(\w+)@@@',q[0])
        if m and len(q)>1: M.setdefault(m[1],{})[q[0]]=int(q[1],16)
    done=0; ALL={int(l.split('\t')[1],16) for l in BT.splitlines() if l.startswith('??_7')}; cand=[]
    for c,t in sorted(M.items()):
        if len(t)<2: continue
        tb=[]
        for s,va in sorted(t.items()):
            k=0
            while k<60 and (k==0 or va+4*k not in ALL) and 0x401000<=(dw(va+4*k) or 0)<0x400000+SEC[0][1]+SEC[0][2] and NM.get('%08x'%(dw(va+4*k) or 0)): k+=1
            tb.append((s,slots(va,k),va))
        if all(x[1] for x in tb): f=obj([x[:2] for x in tb]); g=f[:-4]+'_%d.obj'%len(cand); os.rename(f,g); cand.append((g,tb))
    r=subprocess.run([sys.executable,'-B',HERE+'/vtgate2.py']+[g for g,_ in cand],capture_output=True,text=True,env=dict(os.environ,W=W,VTG_HEAD_BINDINGS=HEADT)).stdout   # one run for all candidates
    for g,tb in cand:
        L=[l for l in r.splitlines() if l.startswith(os.path.basename(g)+' ')]
        if done or len(L)!=len(tb) or any(' OK notes 0' not in l for l in L): continue
        r1=run(g)
        if not good(r1) or 'BASE ' not in r1: continue
        done=1; print('     several bases: '+', '.join('%s %08x (%d)'%(s,va,len(x)) for s,x,va in tb))
        chk('several bases, all slots right: OK, base read from the descriptor',good(r1),r1); a,b=tb[0],tb[1]
        w=list(b[1]); w[-1]='?Wrong@@YAXXZ'; r=run(obj([(b[0],w)])); chk('MISTAKE a wrong slot in the second table',isbad(r,'  %d BAD '%(len(w)-1)),r)
        r=run(obj([(a[0],b[1]),(b[0],a[1])]),tree(lambda x: x.replace(a[0]+'\t%08x'%a[2],a[0]+'\t@').replace(b[0]+'\t%08x'%b[2],b[0]+'\t%08x'%a[2]).replace(a[0]+'\t@',a[0]+'\t%08x'%b[2])))
        chk('MISTAKE the two tables of the class exchanged, slots included',isbad(r,'BAD no base '),r)
    chk('a class with several bases was found',done==1,'')
    # 3b. slots whose landed row is a vendor library function: the name stands in its proof line, not in a Leaf line (0x00CA6340 0x00CA6350 0x00CA6360)
    V='??_7CBaseRenderer@@6BIAMovieSetup@@@'; vs=['?QueryInterface@CBaseFilter@@W3AGJABU_GUID@@PAPAX@Z','?AddRef@CBaseFilter@@W3AGKXZ','?Release@CBaseFilter@@W3AGKXZ',NM['00caaea0'],NM['00caaf10']]
    r=run(obj([(V,vs)])); chk('slots of vendor library rows, named by their proof lines: OK',good(r),r)
    r=run(obj([(V,[vs[0],vs[2],vs[1]]+vs[3:])])); chk('MISTAKE two of them exchanged',isbad(r,'  1 BAD 00ca6350') and '  2 BAD 00ca6360' in r and vs[1] in r,r)
    # 3c. (account C, 2026-12-26) the name in a slot must be the name of the function's own row, not only a name some caller binds
    j=[k for k,x in enumerate(S) if x.startswith(('??_G','??_E'))][0]; i=[k for k in range(3) if k!=j][0]; a='%08x'%dw(AV+4*i); sec='?SecondName@CIsThingAlive@NScript@@UBE_NXZ'; w=list(S); w[i]=sec; call=lambda t: add(sec,int(a,16))(t)
    named=lambda x,nm: lambda t: ''.join(l for l in t.splitlines(True) if l.split('\t')[0].lower()!=x)+'%s\t%s\n'%(x,nm)
    r=run(obj([(A,w)]),tree(call,named(a,S[i]))); chk('MISTAKE a name that only a caller binds, the row has another',isbad(r,'  %d BAD %s %s the row of this function has another name: %s'%(i,a,sec,S[i])),r)
    r=run(obj([(A,S)]),tree(call,named(a,S[i]))); chk('the row\'s own name beside such a second binding: OK',good(r) and 'another name' not in r,r)
    r=run(obj([(A,w)]),tree(call,named(a,sec))); chk('the second name when the row has it: OK',good(r),r)
    x='%08x'%dw(AV+4*j); d0=S[j].replace('??_E','??_G',1); old='?ScalarDeletingDestructor@CIsThingAlive@NScript@@QAEPAXI@Z'; t=tree(add(d0,int(x,16)),named(x,old))
    r=run(obj([(A,S)]),t); chk('MISTAKE a deleting destructor the object does not bring, its row has another name',isbad(r,'  %d BAD %s'%(j,x)) and old in r,r)
    r=run(obj([(A,S),(d0,[None])]),t); chk('the same with the deleting destructor in the object: OK, the row\'s name printed',good(r) and 'HOME_NAME '+old in r and ' OK notes 0' in r,r)
    r=run(obj([(A,S)]),tree(add(d0,int(x,16)),named(x,d0.replace('??_G','??_E',1)))); chk('??_E and ??_G count as one name',good(r),r)
    # 4. vtbetter
    def tab(s,st,va='01000000',k=2,bl=()): return '%s'%s+(' retail %s slots %d %s notes 0'%(va,k,st) if st in ('OK','BAD') else ' '+st)+''.join('\n  '+x for x in bl)
    def out(*t): return '\n'.join(list(t)+['GATE2 '+('OK' if all(' OK notes' in x.split('\n')[0] for x in t) else 'BAD')])+'\n'
    def better(h,w,gone=(),em={},raw=None,addr='00400000',ho='',hb=None):
        d=T+'/b%d'%n; os.makedirs(d); open(d+'/h','w').write(h); open(d+'/n','w').write(raw or w); open(d+'/VT_GONE.tsv','w').write('address\thead_table\temitter\temitter_table\n'+''.join('\t'.join(g)+'\n' for g in gone))
        for k,v in em.items(): open(d+'/vt_%s.txt'%k,'w').write(v)
        p=subprocess.run([sys.executable,'-B',HERE+'/vtbetter.py',addr,d+'/h',d+'/n',d+'/VT_GONE.tsv',d],capture_output=True,text=True,env=dict(os.environ,VTG_HEAD_BINDINGS=hb or HEADT,VTB_HEAD_OBJ=ho)); return p.returncode,p.stdout+p.stderr
    P,Q='??_7P@@6B@','??_7Q@@6B@'; l1,l2='0 BAD 00401000 a want b','1 BAD 00401010 c want d'; pb=tab(P,'BAD',bl=[l1,l2]); po=tab(P,'OK'); qb=tab(Q,'BAD','01000100',bl=[l1]); qo=tab(Q,'OK','01000100')
    c,r=better(out(pb,qb),out(po,qb)); chk('one table cured, the other word for word HEAD\'s: passes, counts printed',c==0 and 'CURED' in r and 'HEAD 2 of 2, now 2 of 2' in r,r)
    c,r=better(out(pb),out(tab(P,'BAD',bl=[l1]))); chk('MISTAKE only less wrong',c==1 and 'STILL_WRONG' in r,r)
    c,r=better(out(pb),out(tab(P,'BAD',bl=[l1,'1 BAD 00401010 e want d']))); chk('MISTAKE a new wrong line beside a removed one',c==1 and 'e want d' in r,r)
    c,r=better(out(pb,qo),out(po,tab(Q,'BAD','01000100',bl=[l1]))); chk('MISTAKE one table cured, another broken',c==1 and 'STILL_WRONG' in r,r)
    c,r=better(out(pb,qb),out(pb,qb,tab('??_7N@@6B@','BAD','01000200',bl=[l1]))); chk('MISTAKE a new wrong table',c==1 and 'NEW_WRONG' in r,r)
    c,r=better(out(pb,qb),out(qb)); chk('MISTAKE a wrong table left the object, nothing said',c==1 and 'GONE' in r,r)
    c,r=better(out(po,qb),out(qb)); chk('MISTAKE a right table left the object, nothing said',c==1 and 'GONE' in r,r)
    G=[('00400000',P,'00500000',P)]
    c,r=better(out(pb,qb),out(qb),G,{'00500000':out(po)}); chk('a table left, the named row emits it OK: passes',c==0 and 'GONE_OK' in r,r)
    c,r=better(out(pb,qb),out(qb),G,{'00500000':out(pb)}); chk('MISTAKE the named row emits it wrong',c==1,r)
    c,r=better(out(pb,qb),out(qb),G,{'00500000':out(qo)}); chk('MISTAKE the named row does not emit it',c==1 and 'not emitted' in r,r)
    c,r=better(out(pb,qb),out(qb),G,{}); chk('MISTAKE no verdict for the named row',c==1,r)
    c,r=better(out(pb,qb),out(qb),G,{'00500000':out(tab(P,'OK','01000300'))}); chk('MISTAKE the named row emits another retail table',c==1 and '01000300' in r,r)
    c,r=better(out(tab(A,'retail vftable not found'),qb),out(qb),[('00400000',A,'00500000',P)],{'00500000':out(po)}); chk('MISTAKE a table HEAD could not read, paired with an address its binding does not have',c==1 and '012c32f0' in r,r)
    c,r=better(out(tab('??_7Fake@@6B@','retail vftable not found')),out(qo),[('00400000','??_7Fake@@6B@','00400000',Q)]); chk('a stand-in name replaced by a table that is OK: passes, the pairing printed for the reviewer',c==0 and "kit's word" in r,r)
    c,r=better(out(pb,qb),out(po,qb),G,{'00500000':out(po)}); chk('MISTAKE a VT_GONE line for a table still there',c==1 and 'still emitted' in r,r)
    c,r=better(out(pb,qb),'',raw='Traceback (most recent call last):\n'); chk('MISTAKE no verdict in the output',c!=0,r)
    c,r=better(out(pb),'',raw=pb+'\nGATE2 OK\n'); chk('MISTAKE a verdict that does not follow from its tables',c!=0,r)
    # 5. one stand-in name that HEAD binds to several tables: retail's own store decides which one the row had
    IP='??_7ManyTables@@6B@'; FA=0x0084b010
    raw=b''.join(struct.pack('<I',dw(FA+4*i)) for i in range(64)); at=[m.start()+2 for m in re.finditer(rb'\xc7[\x00-\x07]',raw) if 0x01220000<=struct.unpack_from('<I',raw,m.start()+2)[0]<0x01300000]; assert at; k0=at[0]; T1=struct.unpack_from('<I',raw,k0)[0]
    hb=T+'/hb5.tsv'; open(hb,'w').write('%s\t%08x\t%08x\n%s\t01000300\t00401000\n'%(IP,T1,FA,IP))
    def fobj(places,code=raw):
        """an object with one function: retail's bytes, an address field for the table at each place"""
        d=bytearray(code)
        for x in places: d[x:x+4]=b'\0\0\0\0'
        syms=[(b'?F@@YAXXZ',1),(IP.encode(),0)]; pos=60+len(d); rel=b''.join(struct.pack('<IIH',x,1,6) for x in places); st=b''; sb=b''
        for s,sec in syms: sb+=struct.pack('<IIIhHBB',0,4+len(st),0,sec,0,2,0); st+=s+b'\0'
        f=T+'/f%d.obj'%n; open(f,'wb').write(struct.pack('<HHIIIHH',0x14c,1,0,pos+len(rel),2,0,0)+struct.pack('<8sIIIIIIHHI',b'.text',0,0,len(d),60,pos,0,len(rel)//10,0,0x60501020)+bytes(d)+rel+sb+struct.pack('<I',4+len(st))+st); return f
    H5=out(tab(IP,'retail vftable not found'),qb); FS='%08x'%FA; G5=[(FS,IP,'00500000',P)]; right={'00500000':out(tab(P,'OK','%08x'%T1))}; other={'00500000':out(tab(P,'OK','01000300'))}
    c,r=better(H5,out(qb),G5,right,addr=FS,hb=hb); chk('MISTAKE several bound tables and no object to decide',c==1 and 'HEAD has it at' in r,r)
    c,r=better(H5,out(qb),G5,right,addr=FS,hb=hb,ho=fobj([k0])); chk('several bound tables, retail\'s store names the emitter\'s: passes',c==0 and 'BY_USE' in r and 'GONE_OK' in r,r)
    c,r=better(H5,out(qb),G5,other,addr=FS,hb=hb,ho=fobj([k0])); chk('MISTAKE the emitter has another of the bound tables',c==1 and '01000300' in r,r)
    c,r=better(H5,out(qb),G5,right,addr=FS,hb=hb,ho=fobj([])); chk('MISTAKE the row does not use the table',c==1 and 'BY_USE' not in r,r)
    c,r=better(H5,out(qb),G5,right,addr=FS,hb=hb,ho=fobj([k0],raw[:20]+b'\x55'+raw[21:] if not k0<=20<k0+4 else b'\x55'+raw[1:])); chk('MISTAKE the object is not this row\'s function',c==1 and 'BY_USE' not in r,r)
    c,r=better(H5,out(qb),G5,right,addr=FS,hb=hb,ho=fobj([k0,(k0+40)%240])); chk('MISTAKE two uses, two addresses',c==1 and 'BY_USE' not in r,r)
finally: shutil.rmtree(T,ignore_errors=True)
print('VTGATE2_TEST %d cases, %d failed'%(n,bad)); sys.exit(1 if bad else 0)

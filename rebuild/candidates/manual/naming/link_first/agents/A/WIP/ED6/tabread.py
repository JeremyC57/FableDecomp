"""tabread.py DIR : every slot of every class table in DIR/on/obj/*.obj against Fable.exe (names from self_symbols, reloc_bindings, Leaf lines; reads only)"""
import os,sys,struct,glob,re,collections
S=os.environ['S']; W=S+'/wt_ed2/'; d=open(os.environ['FABLE_EXE'],'rb').read(); pe,=struct.unpack_from('<I',d,0x3c); n,=struct.unpack_from('<H',d,pe+6); o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; SEC=[struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]
def u4(v):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs: return struct.unpack_from('<I',d,rp+v-va-0x400000)[0]
B=collections.defaultdict(set); nz=lambda x:x.replace('??_E','??_G',1)
for f,a,b in(('self_symbols',0,1),('reloc_bindings',1,0)):
    for l in open(W+'rebuild/oracles/%s.tsv'%f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.fullmatch('0[01][0-9a-fA-F]{6}',q[a]): B[nz(q[b])].add(int(q[a],16))
for f in glob.glob(W+'rebuild/src/compiled/*/*/*.cpp'):
    h=open(f,errors='replace').read(3000); m=re.search(r'^// Leaf: (\S+)',h,re.M)
    if m and 'Unwind' not in f: B[nz(m[1])].add(int(f[-12:-4],16))
tb=sl=bad=0; rows=set(); un=collections.Counter()
for p in sorted(glob.glob(sys.argv[1]+'/on/obj/*.obj')):
    b=open(p,'rb').read(); ns,=struct.unpack_from('<H',b,2); sp,nn=struct.unpack_from('<II',b,8); st=sp+18*nn
    def nm(i): o=sp+18*i; return b[o:o+8].rstrip(b'\0').decode('latin1') if b[o:o+4]!=b'\0'*4 else b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0].decode('latin1')
    i=0
    while i<nn:
        o=sp+18*i; v,sc,_,_,ax=struct.unpack_from('<IhHBB',b,o+8); N=nm(i); i+=1+ax
        if sc<1 or not N.startswith('??_7'): continue
        h=20+40*(sc-1); rr,=struct.unpack_from('<I',b,h+24); nr,=struct.unpack_from('<H',b,h+32); R={struct.unpack_from('<I',b,rr+10*j)[0]-v:nm(struct.unpack_from('<I',b,rr+10*j+4)[0]) for j in range(nr)}; A=B.get(N); tb+=1; rows.add(p[-12:-4])
        if not A: un[N]+=1; continue
        for k,x in sorted(R.items()):
            if k<0 or x.startswith('??_R'): continue
            sl+=1
            if not any(u4(t+k) in B.get(nz(x),()) or (x=='__purecall' and u4(t+k)==next(iter(B.get('__purecall',{0})),0)) for t in A): bad+=1; print('NOT RIGHT' if B.get(nz(x)) else 'NO ADDRESS',p[-12:-4],N,hex(k),x[:80],[hex(u4(t+k) or 0) for t in A])
print('objects with a table',len(rows),'tables',tb,'slots',sl,'not right',bad,'tables without an address',dict(un))

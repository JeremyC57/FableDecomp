"""ctrl.py : (1) planted mistakes (each instruction of the copy left out) for the copies that rest.py and alive.py call same; (2) the five copies that call a function without an address, run with that function's body from each landed object that has one"""
import os,sys,io,contextlib,pickle,hashlib; sys.path.insert(0,os.environ['KEEP']+'/used2')
s=open(os.environ['KEEP']+'/used2/rest.py').read()
with contextlib.redirect_stdout(io.StringIO()): exec(s)
def mut(h,u,cs,n=None,void=0):
    n=n or T[h,u]; c=Copy(u,n,False); b0=next(b for b in c.blob if b<=c.entry<b+len(c.blob[b])); code=c.blob[b0]; cs=[(x+(0,))[:4] for x in cs]; ref=[run(int(h,16),{},*x) for x in cs]; left=[]; ins=list(MD.disasm(code,0))
    for i in ins:
        b=bytearray(code); b[i.address:i.address+i.size]=b'\x90'*i.size
        if not any(diff(r,run(c.entry,{**c.blob,b0:bytes(b)},*x)) for r,x in zip(ref,cs)): left.append('%x %s %s'%(i.address,i.mnemonic,i.op_str))
    print('left out',h,u,len(ins),'found',len(ins)-len(left),left)
surf=[x[:4] for x in surf]
for u in('009f37e0','009f3da0','009f4590'): mut('0041c9c0',u,surf)
mut('004aa140','006562e7',[({**TH,**ptrs(P,5,its),DATA+0x2000:pad*2},[DATA+0x2000,0],P,P+8*n) for n in(0,1,3,5)]); mut('004aa190','006562e7',[({**TH,**ptrs(P,1,[it]),DATA+0x2000:pad*2},[P,0],DATA+0x2000,n) for n in(0,1,3,5) for it in(0,things[1])])
al=[({o:W4(0x12c32f0,0x1238c8c,DATA+0x300,DATA+0x200 if c else 0)+pad,DATA+0x200:W4(c or 7,FN0,DATA+0x380,9)},[f],o,0) for f in(0,1,3) for c in(None,1,2,5)]; mut('00cdf160','00d11930',al,'??_GCIsThingAlive@NScript@@UAEPAXI@Z')
# (2)
D,_,_=pickle.load(open(os.environ['L']+'/helpers/d.pkl','rb')); inv={}
for a,d in D.items():
    for x in d: inv.setdefault(x,[]).append(a)
def callee(h,u,cs):
    c=Copy(u,T[h,u],False); m=c.nobody[0]; seen={}
    for a in inv.get(m,[]):
        if a not in CAT: continue
        try: e=Copy(a,m,False)
        except Exception as x: continue
        k=hashlib.sha1(b''.join(e.blob.values())).hexdigest()[:6]
        if k in seen: seen[k][0]+=1; continue
        # the copy again, its call going to the other object's body, which stands 0x8000 higher
        q=Copy.__new__(Copy); raw=NOB; sh=0x8000; d=Copy(a,m,False) if 0 else None
        class C2(Copy):
            def fn(s,n):
                if not s.at: s.next=CODE+sh
                return Copy.fn(s,n)
        e=C2(a,m,False); ad=dict(names.AD); names.AD[H(m)]='%08x'%e.entry; c=Copy(u,T[h,u],False); names.AD.clear(); names.AD.update(ad); n=0; ex=''
        for x in cs:
            x=(x+(0,))[:4]; r=run(int(h,16),{},*x); y=run(c.entry,{**c.blob,**e.blob},*x); z=diff(r,y)
            if z: n+=1; ex=ex or (z,r['log'],y['log'],y['err'])
        seen[k]=[1,a,len(cs),n,ex,e.nobody]
    print('body supplied',h,u,m[:60]); [print('    form',k,'in',v[0],'objects, e.g.',v[1],'| cases',v[2],'differ',v[3],v[4],[z[:50] for z in v[5]]) for k,v in seen.items()]
import names
callee('0041c9c0','0066ccc0',surf)
callee('004e1cfc','004f932c',[({o:W4(p,p+8 if p else 0,p+16 if p else 0,0x3f800000)+pad,P:pad},[f],o,0) for p in(0,P) for f in(0,1)])
pool=[({o:W4(0x129ca6c,*[0]*60)+b'\0'*256},[f],o,0) for f in(0,1)]
callee('00a14b40','00a148d0',pool)
sh=[({P:b''.join(W4(7,1,2,3,4,5,6,8,9)+bytes([k%8,1,2,3])+W4(k*3,k*5) for k in range(6)),DATA+0x3000:b'\xff'*0x200},[DATA+0x3000,0,0],P,P+0x30*n) for n in(0,1,3,4,6)]
callee('007d14b0','007d2260',sh)

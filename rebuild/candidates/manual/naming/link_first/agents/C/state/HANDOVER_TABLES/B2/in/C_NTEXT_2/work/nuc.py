"""nuc.py: the four unused copies of C_NTEXT_2 (rule 06:30): the CArray constructor searched in Fable.exe by bytes and call target; the three copies of 00628610 in HEAD's objects of row and unit, in the object before the cure and now"""
import sys,os,re,struct
L='SCRATCH/lanes/CD2/'; sys.argv=['x']; exec(open(L+'nt2/dz.py').read()); sys.path.insert(0,L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import decl_check as DC
t=next(s for s in sec if s[0].startswith(b'.text')); v=t[2]+0x400000; b=d[t[4]:t[4]+t[3]]
for m in re.finditer(re.escape(bytes.fromhex('8b442404' '56' '50' '8bf1' 'e8'))+rb'(....)'+re.escape(bytes.fromhex('8bc65ec20400')),b,re.S):
    a=v+m.start(); c=(a+13+struct.unpack('<i',m[1])[0])&0xffffffff
    if c==0x515ad0: print('body with a call to 00515ad0 at %08x'%a)
for x in(0x51a1b0,0x515ad0):
    print('%08x called or jumped to from'%x,['%08x'%(v+m.start()) for m in re.finditer(rb'[\xe8\xe9]',b) if m.start()+5<=len(b) and (v+m.start()+5+struct.unpack_from('<i',b,m.start()+1)[0])&0xffffffff==x],'as data word',d.count(struct.pack('<I',x)))
def fn(o,w):
    s,y=DC.read(o); K=DC._key(s); s_=[K[k] for k in K if k[2]==w and str(k[1]).startswith('.text')]
    return (bytes(s[s_[0]]['raw']),[(a,y[j]['name'],t) for a,j,t in s[s_[0]]['rel']]) if s_ else None
for h,w in(('004855a3','?clear@?$_List_base@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QAEXXZ'),('00485aa7','?erase@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEPAPAVCComponent@NUISystem@@PAPAV34@0@Z'),('00485d25','?clear@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXXZ')):
    q={n:fn(L+'nt2/obj/'+n,w) for n in('h/00628610.obj','h/00625a20.obj','n.b4/00628610.obj','n/00628610.obj','n/00625a20.obj')}
    print(h,{n:len(z[0]) if z else None for n,z in q.items()},'before the cure as in HEAD unit:',q['h/00625a20.obj'] is not None and q['n.b4/00628610.obj']==q['h/00625a20.obj'])
for w in('??0?$CArray@VCMapInfo@@@@QAE@I@Z','??0?$vector@VCPlayerPositionInfo@CWorldMap@@V?$allocator@VCPlayerPositionInfo@CWorldMap@@@std@@@std@@QAE@I@Z'): a,c=fn(L+'nt2/obj/h/005066e0.obj',w),fn(L+'nt2/obj/n/005066e0.obj',w); print(w[:40],'HEAD',a and len(a[0]),'kit',c and len(c[0]),'same',a==c)

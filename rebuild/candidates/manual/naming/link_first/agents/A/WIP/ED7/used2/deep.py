"""deep.py : a function of Fable.exe beside a copy in an object of ours, both run in the unicorn emulator on equal memory, every call followed.
load(row,name,own): puts the copy into the image. A called name goes to its address in Fable.exe (own=False: what the link takes when the home wins), or to the object's own definition when it has one (own=True); class tables and data always to Fable.exe.
A name without an address and without a definition in the object goes to a place that writes NOBODY down. Stand-ins that write down what they get: operator delete, free, malloc, operator new, memmove, and the functions FN0.. (no argument popped) and FN1.. (one popped).
run(): the log, the result, the stack pointer, the kept registers and all memory outside the stack. The block given to delete/free is compared apart ('dead'): what stands in it after the free can nobody see."""
import os,sys,struct,random; sys.path.insert(0,os.environ['KEEP']+'/used2'); from names import *
import unicorn as U, unicorn.x86_const as X
EXE=open(os.environ['FABLE_EXE'],'rb').read(); CODE,DATA,STACK,END=0x3000000,0x4000000,0x5000000,0x6000000; FN0,FN1,NOB=END+0x100,END+0x400,END+0x800
STUB={0xbfe9bc:('delete',1),0xbfea14:('free',1),0xbfea0e:('malloc',1),0xbfea1a:('new',1),0xbfeae6:('memmove',3)}
def image():
    pe=struct.unpack_from('<I',EXE,60)[0]; n,=struct.unpack_from('<H',EXE,pe+6); o,=struct.unpack_from('<H',EXE,pe+20)
    for k in range(n): vs,va,rs,rp=struct.unpack_from('<IIII',EXE,pe+24+o+40*k+8); yield 0x400000+va,EXE[rp:rp+rs]
IM=list(image())
class Copy:
    def __init__(s,row,name,own):
        s.blob={}; s.at={}; s.nobody=[]; s.next=CODE+0x10; s.raw=open(obj(row),'rb').read(); s.secs,s.y=coff(obj(row)); s.own=own; s.entry=s.fn(name)
    def find(s,n): return next((x for x in s.y.values() if x['name']==n and x['sec']>0),None)
    def fn(s,n):
        if n in s.at: return s.at[n]
        x=s.find(n); c=s.secs[x['sec']-1]; base=s.next; s.next+=(len(c['raw'])+31)&~15; s.at[n]=base+x['value']; b=bytearray(c['raw'])
        for o,i,t in c['rel']:
            m=s.y[i]['name']; a=s.res(m,c['ch'],s.y[i]); v=struct.unpack_from('<I',b,o)[0]; struct.pack_into('<I',b,o,(a+v-(base+o+4) if t==20 else a+v)&0xffffffff)
        s.blob[base]=bytes(b); return s.at[n]
    def res(s,m,ch,y):
        a=ADDR(m); d=s.find(m); code=d is not None and s.secs[d['sec']-1]['ch']&0x20
        if s.own and code: return s.fn(m)
        if a: return int(a,16)
        if d is not None: return s.fn(m)
        s.nobody.append(m); return NOB
def run(entry,blobs,mem,args,ecx,edx=0x11111111,limit=20000,extra={}):   # extra: address -> (name, arguments popped, function(emulator, arguments, ecx) -> eax)
    u=U.Uc(U.UC_ARCH_X86,U.UC_MODE_32); u.mem_map(0x400000,0x1800000)
    for b,d in IM: u.mem_write(b,d)
    for b in (CODE,DATA,STACK,END): u.mem_map(b,0x100000 if b==DATA else 0x20000)
    for b,d in blobs.items(): u.mem_write(b,d)
    for b,d in mem.items(): u.mem_write(b,d)
    log=[]; dead={}; R={'heap':DATA+0x80000}; g=lambda a:struct.unpack('<I',u.mem_read(a,4))[0]
    def code(u,a,n,_):
        k=None
        if a in STUB: k=STUB[a]
        elif FN0<=a<FN0+0x100: k=('fn%x'%(a-FN0),0)
        elif FN1<=a<FN1+0x100: k=('fnp%x'%(a-FN1),1)
        elif a==NOB: log.append('NOBODY'); u.emu_stop(); return
        if not k: return
        sp=u.reg_read(X.UC_X86_REG_ESP); ar=[g(sp+4+4*j) for j in range(k[1])]; e=(k[0],*ar,*([u.reg_read(X.UC_X86_REG_ECX)] if k[0].startswith('fn') else [])); r=0xA5A5A5A5; pop=4
        if k[0] in('delete','free') and ar[0]: dead[ar[0]]=bytes(u.mem_read(ar[0],0x80))
        if k[0] in('malloc','new'): r=R['heap']; R['heap']+=(ar[0]+31)&~15
        if k[0]=='memmove': u.mem_write(ar[0],bytes(u.mem_read(ar[1],ar[2]))) if ar[2] else None; r=ar[0]
        if k[0].startswith('fnp'): pop=8
        log.append(e); [u.reg_write(q,0xA5A5A5A5) for q in(X.UC_X86_REG_ECX,X.UC_X86_REG_EDX)]; u.reg_write(X.UC_X86_REG_EAX,r); ra=g(sp); u.reg_write(X.UC_X86_REG_ESP,sp+pop); u.reg_write(X.UC_X86_REG_EIP,ra)
    u.hook_add(U.UC_HOOK_CODE,code,begin=0xbfe900,end=0xbfeb00); u.hook_add(U.UC_HOOK_CODE,code,begin=END,end=END+0xfff)
    def more(u,a,n,_):
        if a not in extra: return
        nm,k,f=extra[a]; sp=u.reg_read(X.UC_X86_REG_ESP); ar=[g(sp+4+4*j) for j in range(k)]; cx=u.reg_read(X.UC_X86_REG_ECX); e,r=f(u,ar,cx); log.append((nm,cx,*e)); [u.reg_write(q,0xA5A5A5A5) for q in(X.UC_X86_REG_ECX,X.UC_X86_REG_EDX)]
        u.reg_write(X.UC_X86_REG_EAX,r&0xffffffff); ra=g(sp); u.reg_write(X.UC_X86_REG_ESP,sp+4+4*k); u.reg_write(X.UC_X86_REG_EIP,ra)
    for a in extra: u.hook_add(U.UC_HOOK_CODE,more,begin=a,end=a)
    sp=STACK+0x10000-4*len(args)-4; u.mem_write(sp,struct.pack('<I',END+0xff0)+b''.join(struct.pack('<I',a&0xffffffff) for a in args)); K={X.UC_X86_REG_EBX:0xB1,X.UC_X86_REG_ESI:0xB2,X.UC_X86_REG_EDI:0xB3,X.UC_X86_REG_EBP:0xB4}
    for r,v in K.items(): u.reg_write(r,v)
    u.reg_write(X.UC_X86_REG_ESP,sp); u.reg_write(X.UC_X86_REG_ECX,ecx); u.reg_write(X.UC_X86_REG_EDX,edx); err=''
    try: u.emu_start(entry,END+0xff0,count=limit)
    except U.UcError as e: err='%s at %x'%(e,u.reg_read(X.UC_X86_REG_EIP))
    m=bytearray(u.mem_read(DATA,0x100000)); 
    for p in dead: m[p-DATA:p-DATA+0x80]=b'\0'*0x80
    gl=bytes(u.mem_read(0x1300000,0x200000)); return dict(err=err,end=u.reg_read(X.UC_X86_REG_EIP)==END+0xff0,log=log,eax=u.reg_read(X.UC_X86_REG_EAX),esp=u.reg_read(X.UC_X86_REG_ESP),kept=[u.reg_read(r) for r in K],mem=bytes(m),dead=dead,glob=gl)
def diff(a,b): return [k for k in('err','end','log','eax','esp','kept','mem','glob','dead') if a[k]!=b[k]]
W4=lambda *v:b''.join(struct.pack('<I',x&0xffffffff) for x in v)

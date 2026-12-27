"""alignchk.py KIT : section alignment of each row's own function, HEAD's object against the trial object: a change that the address in Fable.exe does not decide stops respell_batch (leafeq: 'section alignment differs only'; C_ACTION_11 0x008CF8F0, 2026-12-25)."""
import sys,struct,os
S='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; K=sys.argv[1]; R=S+'r/'+K+'/'; H={}
for l in open('/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: H[q[0]]=q[1]
N=dict(H)
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
for _a,(_o,_n) in hand0.own(R).items(): N[_a]=_n; H[_a]=_o
for l in open(R+'cc/kit.tsv'):
    q=l.rstrip('\n').split('\t'); N.setdefault(q[0],q[1])
import re
for f in ('try.out','rk1.txt'):
    for a,n in re.findall(r'(?m)^([0-9a-f]{8}) EQUAL (\S+)',open(R+f,errors='replace').read()) if os.path.exists(R+f) else []: N.setdefault(a,n)
def al(p,nm):
    b=open(p,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0
    while i<ny:
        o=sp+18*i; n=b[o:o+8]; n=b[st+struct.unpack('<I',n[4:])[0]:].split(b'\0',1)[0] if n[:4]==b'\0\0\0\0' else n.rstrip(b'\0'); s,=struct.unpack_from('<h',b,o+12)
        if s>0 and n.decode('latin-1')==nm:
            c=struct.unpack_from('<I',b,20+40*(s-1)+36)[0]; return 1<<(((c>>20)&15)-1) if (c>>20)&15 else 16
        i+=1+b[o+17]
n=bad=0
for a in open(R+'in.txt').read().split():
    h=R+'cc/head/%s.obj'%a; w=R+'cc/new/%s.obj'%a
    if not(os.path.exists(h) and os.path.exists(w)): continue
    y=al(w,N.get(a,'')); x=al(h,H.get(a) or N.get(a,'')) or al(h,N.get(a,''))
    if not(x and y): print('NOT READ',a)
    if x and y: n+=1
    if x and y and x!=y: 
        r=int(a,16); ok=r%y==0 and r%x!=0; r%=16; bad+=not ok
        print('ALIGN',a,'HEAD',x,'new',y,'address mod 16 =',r,'(better)' if ok else '')
print('ALIGNCHK',K,'compared',n,'to look at',bad)

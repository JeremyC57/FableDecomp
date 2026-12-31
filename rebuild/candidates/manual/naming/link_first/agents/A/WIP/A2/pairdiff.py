"""pairdiff.py HOME[:ROW] ... : one differing copy per home beside the home's landed object (bytes disassembled, unified diff), to see what kind of edit cures it. Compiles HEAD's text of both."""
import os,sys,difflib
sys.path.insert(0,os.environ['KEEP']); A=sys.argv[1:]; sys.argv[1:]=[]
import curetable as C; from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_32); by={}
for a,ps in C.P.items():
    for h,g,b in ps: by.setdefault(h,[]).append((a,g,b))
def ls(x):
    r={a:n for a,t,n in x[1]}; o=[]
    for i in md.disasm(x[0],0): n=next((r[k] for k in range(i.address,i.address+i.size) if k in r),''); o.append((i.mnemonic+' '+(i.op_str if not i.mnemonic.startswith('j') else 'L')+('  <'+n[:60]+'>' if n else '')))
    return o
for q in A:
    h,_,r=q.partition(':'); a,g,b=next((x for x in by[h] if not r or x[0]==r)); kv=C.ent[a]; o=C.D+'/o/pd_%s.obj'%os.getpid()
    ok=C.comptext(C.text(kv),o,kv); F=C.read(o)[0]; H=C.home(h).get(g); N=F.get(g); print('=====',h,a,len(by[h]),'pairs',b,g[:110],'home',H and len(H[0]),'copy',N and len(N[0]))
    if H and N: print('\n'.join(l for l in list(difflib.unified_diff(ls(H),ls(N),'home','copy',lineterm='',n=1))[2:40]))

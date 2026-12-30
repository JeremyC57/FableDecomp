"""dz.py ROW..: disassembly of the row's own function with the names at the relocations"""
import sys,re,subprocess
L='SCRATCH/lanes/CD2/'; sys.path.insert(0,L+'x5'); import os
os.environ['FABLE_EXE']=subprocess.run(['bash','-c','source %sht.sh >/dev/null 2>&1; echo $FABLE_EXE'%L],capture_output=True,text=True).stdout.strip()
A=sys.argv[1:]; sys.argv=['x']
import fn,capstone,gens
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); NM=gens.NM
for r in A:
    o=L+f'x24/obj/n/{r}.obj'; b=open(o,'rb').read(); s=NM[r]
    if os.environ.get('SYM'): s=[x.decode() for x in b.split(b'\0') if os.environ['SYM'].encode() in x and x[:1]==b'?'][0]
    q=fn.fn(o,s)
    if not q:
        k=s.split('?A0x')[0]; s=[x.decode() for x in b.split(b'\0') if x.decode('latin1').startswith(k)][0]; q=fn.fn(o,s)
    d,R=q; rel={x:n for x,n,_ in R}; U=gens.undname([n for n in rel.values() if n[0]=='?']); print('=====',r,len(d))
    l=''
    for i in md.disasm(bytes(d),0):
        n=[rel[k] for k in range(i.address,i.address+i.size) if k in rel]; n=re.sub(r'(public|private|protected): |__thiscall |class |struct ','',U.get(n[0],n[0]))[:90] if n else ''
        l+=f'{i.address:x} {i.mnemonic} {re.sub("dword ptr ","",i.op_str)}'+(f' <{n}>' if n else '')+'\n'
    print(l)

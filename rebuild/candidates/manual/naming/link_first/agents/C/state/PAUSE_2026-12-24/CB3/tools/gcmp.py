# gcmp.py SRCDIR ROW...: for a draft whose class's deleting destructor differs from Fable.exe: retail's calls against the object's calls
import os,sys,re,subprocess,struct
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC
from capstone import *; md=Cs(CS_ARCH_X86,CS_MODE_32)
nm={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    c=l.split('\t'); nm.setdefault(c[0],c[1])
d=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',d,0x3c)[0]; k=struct.unpack_from('<H',d,e+6)[0]; o=e+24+struct.unpack_from('<H',d,e+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(k)]
def rd(a,n):
    for vs,va,rs,ro in S:
        if va<=a-0x400000<va+rs: return d[a-0x400000-va+ro:][:n]
for r in sys.argv[2:]:
    subprocess.run(['python3',L+'/tools/headneq.py',f'{r}={sys.argv[1]}/{r}.cpp'],capture_output=True); q=f'{L}/nv/hn/{r}.obj'
    v=subprocess.run(['python3',LT+'/coordinator/vtgate2.py',q],capture_output=True,text=True).stdout
    for m in re.finditer(r' 0 (?:BAD|OK) (\w{8}) \?\?_E(\S+) NOTE \?\?_G bytes NEQ',v):
        a=int(m[1],16); out=[]
        for x in md.disasm(rd(a,200),a):
            if x.mnemonic in('call','jmp') and x.op_str.startswith('0x'): t=int(x.op_str,16); (a<=t<a+200) or out.append('%s %08x %s'%(x.mnemonic,t,nm.get('%08x'%t,'?')[:60]))
            elif 'ptr' in x.op_str and ('call' in x.mnemonic or ', 0x12' in x.op_str): out.append(x.mnemonic+' '+x.op_str)
            if x.mnemonic=='ret': n=x.address+x.size-a; break
        s,y=DC.read(q); mine=[]
        for k2,i in DC._key(s).items():
            if k2[2]=='??_G'+m[2] and k2[1].startswith('.text'): z=s[i]['size']; mine=[y[j]['name'][:60] for of,j,t in sorted(s[i]['rel'])]
        print(f'{r} {m[1]} ??_G{m[2][:50]} retail {n} mine {z}\n   R: '+' | '.join(out)+'\n   M: '+' | '.join(mine))

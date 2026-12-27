#!/usr/bin/env python3
"""retbytes.py FILE.. (FABLE_EXE set) : comment lines against Fable.exe.
1 'Retail bytes:' (and its continuation lines): the instruction names in order against the bytes; each "offset X::`vftable'" against the RTTI name of the table that is stored there.
2 every '0x01xxxxxx' that is a class table on a comment line: its RTTI class must be named on that line or the two beside it.
Prints BAD lines and 'NAME?' lines (to read)."""
import sys,os,re,struct
from capstone import *
d=open(os.environ['FABLE_EXE'],'rb').read(); M=Cs(CS_ARCH_X86,CS_MODE_32)
g=lambda v:struct.unpack_from('<I',d,v-0x400000)[0]
def nm(t):
    try:
        p=g(g(t-4)+12)+8-0x400000; s=d[p:p+200].split(b'\0')[0].decode(); return s if s.startswith('.?A') else ''
    except Exception: return ''
cl=lambda n:re.sub(r'^\.\?A[VU](\?\$)?','',n).split('@')[0]
bad=q=0
for f in sys.argv[1:]:
    m=re.search(r'(?:_|/|^)([0-9a-f]{8})\.cpp$',f)
    T=open(f,errors='replace').read().split('\n'); s=f.split('/')[-1][-12:-4]
    if m:
        a=int(m.group(1),16)
        for i,l in enumerate(T):
            if 'Retail bytes:' in l:
                t=l.split('Retail bytes:')[1]; j=i+1
                while j<len(T) and re.match(r'//\s{6,}\S',T[j]): t+=' '+T[j].lstrip('/ '); j+=1
                its=[x.strip() for x in t.split(' ; ') if x.strip(' ;')]; ins=list(M.disasm(d[a-0x400000:a-0x400000+15*len(its)+300],a)); k=0
                for x in its:
                    x=re.sub(r'^\w+:\s*','',x)
                    if x.startswith('('): k=None; break
                    w=x.split()[0]
                    if k>=len(ins) or ins[k].mnemonic.split()[-1]!=w.lower(): bad+=1; print('BAD %s:%d "%s" where Fable.exe has %s %s'%(s,i+1,x[:60],ins[k].mnemonic,ins[k].op_str)); break
                    v=re.search(r"offset ([\w:<>, *]+)::`?vftable",x)
                    if v:
                        z=re.search(r', (0x1[23][0-9a-f]{5})$',ins[k].op_str); n=cl(nm(int(z.group(1),16))) if z else '?'
                        if n!=v.group(1).split('::')[-1].split('<')[0]: bad+=1; print('BAD %s:%d stores %s = %s, text says %s'%(s,i+1,z and z.group(1),n,v.group(1)))
                    k+=1
    for i,l in enumerate(T):
        p=l.find('//')
        if p<0: continue
        for z in set(re.findall(r'0x0?(1[23][0-9A-Fa-f]{5})\b',l[p:])):
            n=nm(int(z,16))
            if n and cl(n) not in ' '.join(T[max(0,i-2):i+3]): q+=1; print('NAME? %s:%d 0x%s is %s: %s'%(s,i+1,z,n,l[p:].strip()[:140]))
print('retbytes: %d BAD, %d NAME?'%(bad,q))

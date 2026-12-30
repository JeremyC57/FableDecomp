"""builds pdbsyms_X.txt: every decorated name (starts with ? or _ or @) in the page-joined streams of the PDB files"""
import re,struct,os
D='SCRATCH/pdb/debug tlc/'
def streams(b):
    ps,_,_,ds,_,mp=struct.unpack_from('<6I',b,32); pg=lambda k:b[k*ps:k*ps+ps]; n=lambda x:(x+ps-1)//ps
    q=struct.unpack_from('<%dI'%n(ds),b,mp*ps); X=b''.join(pg(k) for k in q)[:ds]; c=struct.unpack_from('<I',X)[0]; z=struct.unpack_from('<%dI'%c,X,4); o=4+4*c
    for s in z:
        s=0 if s==0xffffffff else s; p=struct.unpack_from('<%dI'%n(s),X,o); o+=4*n(s); yield b''.join(pg(k) for k in p)[:s]
for f in os.listdir(D):
    if not f.endswith('.pdb'): continue
    b=open(D+f,'rb').read(); A=set()
    for s in streams(b): A|=set(re.findall(rb'\?[\x21-\x7e]{4,}(?=\0)',s))
    # names may follow another byte that is printable: keep suffixes from the first '?'
    open('pdbsyms_%s.txt'%f[:-4],'wb').write(b'\n'.join(sorted(A))); print(f,len(A),flush=True)

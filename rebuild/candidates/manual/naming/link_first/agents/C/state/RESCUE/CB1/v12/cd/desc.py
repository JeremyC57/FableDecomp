# desc.py (run by mkkit.sh in place of desc3.py): the names come from the GameCODA library, one source; basis and wording as the landed line of 0x00C3F000
import os,subprocess,sys
L=os.environ['L']; K='C_CODACTOR_1'; subprocess.run([sys.executable,L+'/v12/pk/desc3.py',K,L+'/v12/cd'],check=True)
N={'00c3cea0':'GameCODA SDK 2.10 CODAApi.lib, CodaContext.obj: the same name and the same 25 bytes, relocations masked; CCodaContext::Create 0x00C3DFD0 passes it on for its array of environments; no PDB name',
   '00c3d970':'GameCODA SDK 2.10 CODAApi.lib, CodaContext.obj: the same name and the same 18 bytes, relocations masked; CCodaContext::Create 0x00C3DFD0 passes it on for its array of 3D sources; no PDB name'}
p=L+'/k/%s/DESCRIPTIVE.tsv'%K; o=[]
for l in open(p).read().splitlines():
    q=l.split('\t')
    if len(q)>4 and q[1] in N: q[3]='one-source:gamecoda-sdk'; q[4]=N[q[1]]
    o.append('\t'.join(q))
open(p,'w').write('\n'.join(o)+'\n')
p=L+'/k/%s.spec.tsv'%K; o=[]
for l in open(p).read().splitlines():
    q=l.split('\t')
    if q[0] in N and not q[1].startswith('='): q[3]=N[q[0]]
    o.append('\t'.join(q))
open(p,'w').write('\n'.join(o)+'\n')

"""labelev.py KIT RAWNAME_OUT: the evidence column of k/KIT.spec.tsv: in place of desc3.py's text for the audio library, the PDB files that hold the row's name (rawname.py output); names in no PDB keep only the role and their DESCRIPTIVE line"""
import os,re,sys
L=os.environ['L']; K,R=sys.argv[1:3]; X='libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d; '
P={}
for l in open(R):
    m=re.match(r'(?:ok|DIFF)\s+([0-9a-f]{8}) raw: ([^|]*)\|',l)
    if m: P[m[1]]=[x+'.pdb' for x in m[2].split() if x!='-']
D={q[1]:q[4] for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/DESCRIPTIVE.tsv'%K)) if len(q)>4 and q[0]=='add'}
o=[];n=0
for l in open(L+'/k/%s.spec.tsv'%K):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[3].startswith(X):
        a=q[0]; p=P[a]; assert p or a in D,a
        e=('Name: '+(', '.join(p[:-1])+' and '+p[-1] if len(p)>1 else p[0])) if p else 'descriptive, '+D[a].split('; was:')[0]
        q[3]=e+'; '+q[3][len(X):]; n+=1
    o.append('\t'.join(q))
open(L+'/k/%s.spec.tsv'%K,'w').write('\n'.join(o)+'\n'); print(K,'lines',n)

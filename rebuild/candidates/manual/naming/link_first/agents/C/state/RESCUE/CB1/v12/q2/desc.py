# desc.py (run by mkkit.sh): desc3.py writes the class lines; descriptive are the STLport instances whose spelling changes and 004ebdf1, which got no line in C_OPENTAB_2
import os,re,subprocess
L=os.environ['L']; K='C_QUADRICS_2'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/q2'],check=True)
own={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
B="no PDB lists this STLport 4.6 instance (the PDB builds use another STL); "
D={}
for a,(o,n) in own.items():
    t=open(L+'/v12/q2/src/%s.cpp'%a).read()
    if (o==n and a!='004ebdf1') or '// Name: no PDB' not in t: continue
    f=re.search(r'STLport 4\.6 (_\w+\.[hc])',t.split('\n')[0]); r=re.search(r'(?:one call|two calls|two references|ten calls)[^.]*',t)[0]
    D[a]=B+(f[1] if f else '_tree.h')+'; Fable.exe: '+r+('' if o==n else '; was:'+o)
with open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(('add',a,own[a][1],'one-source:caller-binding',D[a]))+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_q2.out'],check=True)

# the flags of flags.tsv, in place of the /EHsc that desc3.py writes for every file in flags/
import glob
ct=open(glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r','')
def cat(a): i=ct.find("Address = '%s'"%a); m=re.search(r"CompilerFlags = '([^']*)'",ct[i:ct.index('\n    }',i)]); return m[1] if m else '-'
sp=L+'/k/%s.spec.tsv'%K; keep=[l for l in open(sp).read().splitlines() if l.split('\t')[1]!='=flags']
fl=[l.split('\t') for l in open(L+'/v12/q2/flags.tsv').read().splitlines()]
open(sp,'w').write('\n'.join(sorted(keep+['\t'.join((q[0],'=flags',cat(q[0]),q[3])) for q in fl]))+'\n'); print('flags of flags.tsv',len(fl))

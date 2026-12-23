"""newundef.py ROWSFILE OBJDIR : undefined names a new object has and its HEAD object lacks, that no landed row carries as its own name (// Leaf: line or self_symbols). A link would miss them. N.B. ??_E / ??_G are read as one."""
import sys,os,subprocess,re
R=sys.argv[1]; O=sys.argv[2]; W=os.environ['W']; E=lambda n:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n.replace('??_E','??_G')); kn=set()
for l in subprocess.run(['grep','-rhoP',r'^// Leaf:\s*\K\S+',W+'/rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout.splitlines(): kn.add(E(l))
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'): kn.add(E(l.split('\t')[1]))
u=lambda p:{l.split()[-1] for l in subprocess.run(['llvm-nm','-u',p],capture_output=True,text=True).stdout.splitlines() if l.strip()}
n=0; bad=set()
for a in open(R).read().split():
    x=u(O+'/'+a+'.new.obj')-u(O+'/'+a+'.head.obj'); m=[y for y in x if E(y) not in kn]; n+=len(x)
    if m: print(a,*m); bad.add(a)
print(len(kn),'landed names;',n,'names new in the objects,',len(bad),'rows with one that no landed row carries')

"""firstname.py KIT: the function named in the first comment line of each stage source and test against the row's Leaf (class and member); prints those that differ. Nothing is written."""
import os,re,sys,subprocess
S=os.environ['S']; k=sys.argv[1]; st=S+'/codex_review/kits/%s/stage/rebuild/'%k; leaf={}
def und(s):
    t=subprocess.run(['llvm-undname','--no-access-specifier','--no-calling-convention','--no-return-type','--no-member-type',s],capture_output=True,text=True).stdout.split('\n'); return [x for x in t if x][-1]
n=0
for d in('src/compiled','tests'):
    for r,_,fs in os.walk(st+d):
        for f in sorted(fs):
            if not f.endswith('.cpp'): continue
            a=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',f).group(1); t=open(os.path.join(r,f),encoding='latin-1').read().split('\n')
            if d!='tests':
                l=next((x for x in t if x.startswith('// Leaf:')),''); q=l[8:].strip().split(' ')[0]
                if q.startswith('?'): leaf[a]=re.sub(r'\b(class|struct|enum) ','',und(q))
            if a not in leaf: continue
            m=[x for x in re.findall(r'((?:\w+(?:<[^()]*?>)?::)*[~\w]+)\s*\(',leaf[a])]
            mem=re.sub(r'<.*>','',leaf[a].split('(')[0]).split('::')[-1].strip(); c=next((x for x in t if '//' in x),'')
            if 'Unwind' in f: continue
            if mem and mem not in c and not mem.startswith(('`','operator')): n+=1; print(d[:4],a,mem,'|',c[:230])
print('first lines without the row name',n)

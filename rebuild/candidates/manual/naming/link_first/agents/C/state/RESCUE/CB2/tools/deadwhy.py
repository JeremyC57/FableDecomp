"""deadwhy.py : for each line of tmp/dead17.tsv (address, old name, witness row): the name that the witness's present object has for the address (census pairs), whether the witness is a thin row now,
and which kits' RENAME/RENAMED/TABLE_CHANGES name the old spelling. cwd: a tree at HEAD. Reads only."""
import sys,os,glob,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; T=os.getcwd(); sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
P,miss=CP.pairs(T,S+'/census/cache'); N={}
for (x,t),v in CP.binders(P).items():
    for r in v: N.setdefault((r,t.lower().replace('0x','')),set()).add(x)
F=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'); F={l[-12:-4]:l for l in F if l.endswith('.cpp')}
KD=sorted(set(glob.glob(S+'/codex_review/kits/C_*'))|set(glob.glob(T+'/**/agents/C/kits/C_*',recursive=True)))
for l in open(L+'/tmp/dead17.tsv'):
    a,n,w=l.rstrip('\n').split('\t'); t=open(F[w],errors='replace').read(); c=[x for x in t.split('\n') if x.strip() and not x.strip().startswith('//')]
    ks=[]
    for d in KD:
        for f in('RENAME.tsv','RENAMED.tsv','TABLE_CHANGES.tsv','DEFINER_KEPT.tsv'):
            p=d+'/'+f
            if os.path.exists(p):
                for q in open(p,errors='replace'):
                    if n in q.split('\t') and (w in q or a in q or f=='DEFINER_KEPT.tsv'): ks.append(os.path.basename(d)+':'+f[:7]+(':'+q.split('\t')[0] if f[0]=='T' else '')); break
    print(a,n[:60],'w',w,'| now binds',sorted(N.get((w,a),['-']))[0][:70],'| thin' if len(c)==1 and 'src/compiled' in c[0] else '| own text','|',' '.join(sorted(set(ks)))[:200])

"""samehand.py KDIR : HAND.tsv identity lines (owner, name, name, owner) for the kit's rows that keep their name; the name as the new object try/mk/<addr>.n.obj defines it"""
import sys,os,glob,subprocess,re
R='/opt/fable_lane/p9_b6/'; K=sys.argv[1]
S={l.split('\t')[0]:l.split('\t')[1] for l in open(R+'wt3/rebuild/oracles/self_symbols.tsv',encoding='utf-8') if l.count('\t')>1}
o=['owner\told\tnew\ttarget']
for f in sorted(glob.glob(K+'/thin/*.cpp')):
    a=os.path.basename(f)[:-4]; d=[l.split()[-1] for l in subprocess.run(['llvm-nm','--defined-only',f'{R}try/mk/{a}.n.obj'],capture_output=True,text=True).stdout.splitlines()]
    s=S.get(a); lf=re.search(r'// Leaf: (\S+)',open(f).read())[1]
    n=s if s in d else lf if lf in d else None
    if s!=lf: print('note',a,'self',s,'leaf',lf)
    assert n,(a,s,lf); o.append(f'{a}\t{n}\t{n}\t{a}')
open(K+'/HAND.tsv','w').write('\n'.join(o)+'\n'); print(K,len(o)-1)

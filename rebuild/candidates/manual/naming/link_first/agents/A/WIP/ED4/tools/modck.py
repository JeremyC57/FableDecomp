"""modck.py KEEPFOLDER... : callee names of HAND.tsv whose class stands nowhere among the 12 nearest functions (manifest module or landed name) and is not the caller's class: a landed name that may be propagated from a twin"""
import sys,bisect,os,re
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l and len(l.split('\t')[0])==8}
M={l.split('\t')[0]:l.split('\t')[2]+'::'+l.split('\t')[1] for l in open('rebuild/manifest/functions.tsv',errors='replace')}; k=sorted(set(M)|set(SS))
cl=lambda n:set(re.findall(r'C[A-Z]\w+|N[A-Z]\w+|S[A-Z]\w+|_Rb_tree|_List_base|vector',n))
for d in sys.argv[1:]:
    print('==',d); done=set()
    for l in open(os.environ['KEEP']+'/'+d+'/HAND.tsv').read().splitlines()[1:]:
        r,o,n,t=l.split('\t')[:4]
        if t in done or r==t or re.search(r'\?\$|^\?\?[23_]|@std@@',n): continue
        done.add(t); i=bisect.bisect_left(k,t); w=[a for a in k[max(0,i-6):i+7] if a!=t]; near=set().union(*[cl(SS.get(a,''))|cl(M.get(a,'')) for a in w])
        c=cl(re.sub(r'^\?+\w+@','@',n).split('@@')[0]) or cl(n)
        if not c & near: print(r,t,n[:90],'| near:',' '.join(sorted(x for x in near if x[0] in 'CN'))[:110],'| caller',SS.get(r,'')[:60])

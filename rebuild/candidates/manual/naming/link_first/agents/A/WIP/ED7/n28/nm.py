"""nm.py REGEX... : every name of FableWin.pdb (F), Ego_r.pdb (E) and every landed name (L) that matches, with object, size and landed address"""
import sys,re,os; sys.path.insert(0,os.environ['L']+'/n28'); from ob import home,W
Z=lambda q:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',q)
for rx in sys.argv[1:]:
    print('==',rx); seen=set()
    for t,f in (('F','fablewin'),('E','egor')):
        for l in open(W+'ghidra_out/%s_obj_functions.tsv'%f,errors='replace'):
            p=l.rstrip('\n').split('\t')
            if len(p)>6 and re.search(rx,p[6]): seen.add(Z(p[6])); print(' ',t,re.split(r'[\\/]',p[0])[-1],p[2],p[3],'home='+','.join(home.get(Z(p[6]),['-'])),p[6][:200])
    for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace'):
        p=l.rstrip('\n').split('\t')
        if len(p)>1 and re.search(rx,p[1]) and Z(p[1]) not in seen: print('  L',p[0],p[1][:200])

import os,re,glob
L=os.environ['L'];D=L+'/v12/pk1/';H=glob.glob(L+'/v12/kt/head_*')[0]
def path(a): return glob.glob(H+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]
def old(a):
    m=re.search(r'Leaf: (\S+)',open(path(a),encoding='latin-1').read())
    if m: return m[1]
    for l in open(H+'/rebuild/oracles/self_symbols.tsv'):
        if l.startswith(a): return l.split('\t')[1]
    return '?'
def w(a,s): open(D+'src/%s.cpp'%a,'w').write(s)
def nm(a): return '// Naming (kit C_PKTABLES_1, 2026-12-25): the self was %s.\n'%old(a)

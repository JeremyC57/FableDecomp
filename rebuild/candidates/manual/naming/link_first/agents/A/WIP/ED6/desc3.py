"""desc3.py PART : HEAD's descriptive lines of the three functors of an unnamed namespace take the spelling with the hash that the row's own object writes (replace lines in extra/DESCRIPTIVE.tsv)"""
import os,sys,glob
S=os.environ['S']; P=sys.argv[1]; W=S+'/wt_ed2/'; d=S+'/lanes/ED2/kit_C_ONE_%s/extra/DESCRIPTIVE.tsv'%P; t=open(d,encoding='latin1').read().rstrip('\n')+'\n'
H={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='latin1') if l.count('\t')>2}
for a in ('007100a0','0085a9c0','00807b70'):
    n=next(l[8:].strip() for l in open(glob.glob(S+'/lanes/ED2/n1/w/%s/rebuild/src/compiled/*/*/*_%s.cpp'%(P,a))[0],encoding='latin1') if l.startswith('// Leaf:'))
    if '\t%s\t'%a in t or H[a][1]==n: continue
    t+='\t'.join(('replace',a,n,H[a][2],H[a][3]+' was:'+H[a][1]))+'\n'; print('descriptive',a,n[-60:])
open(d,'w',encoding='latin1').write(t)

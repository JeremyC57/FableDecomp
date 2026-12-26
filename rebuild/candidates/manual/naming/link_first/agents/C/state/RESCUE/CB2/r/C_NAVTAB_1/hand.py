import re,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_NAVTAB_1/'; W=S+'wt_cb2_h/'
self_={q[0]:q[1] for q in (l.split('\t') for l in open(W+'rebuild/oracles/self_symbols.tsv')) if len(q)>1}
H=N=T=''
for f in sorted(glob.glob(R+'e/*.cpp')):
    a=f[-12:-4]; lf=re.search(r'Leaf: (\S+)',open(f,encoding='latin1').read())[1]
    h=glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]; hl=re.search(r'Leaf: (\S+)',open(h,encoding='latin1').read()); hl=hl[1] if hl else None
    old=self_.get(a) or hl
    if old!=lf: H+='\t'.join((a,old,lf,a))+'\n'; N+=a+'\t'+lf+'\n'
    T+='%s EQUAL %s\n'%(a,lf)
open(R+'HAND0.tsv','w').write(H); open(R+'new_names.tsv','w').write(N); open(R+'try.out','w').write(T); print(H)

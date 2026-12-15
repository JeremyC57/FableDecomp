import sys,collections,os,subprocess
S=sys.argv[1]; P=sys.argv[2]; FL=S+'/names3/flink'
pd={}; st={}
for l in open(FL+'/PICKANY_DIFF.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]!='symbol': pd[p[0]]=dict(x.split(':') for x in p[5].split())
for l in open(FL+'/PICKANY_DIFF.strong.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]!='symbol': st[p[0]]=dict(x.split(':') for x in p[3].split())
sys.path.insert(0,FL)
import importlib.util
spec=importlib.util.spec_from_file_location('pk',FL+'/pickany.py')
src=open(FL+'/pickany.py').read().split('objdir, outp')[0]; ns={}; exec(src,ns); read=ns['read']
rows=[l.rstrip('\n').split('\t') for l in open(P)][1:]
out=[]; C=collections.Counter()
for h,c,v,sel,sz,cause,sym in rows:
    d=pd.get(sym,{}); s=st.get(sym,{})
    def kind(a):
        f=FL+'/obj/%s.obj'%a
        if not os.path.exists(f): return 'no_object'
        k=[x for x in read(f) if x[0]==sym]
        return k[0][1] if k else 'not_defined'
    kh,kc=kind(h),kind(c)
    if h in d and c in d: r='in_pickany_diff' if d[h]!=d[c] else 'same_copy_here'
    elif s and (s.get(c) in ('nodup','strong') or s.get(h) in ('nodup','strong')): r='in_strong_list (a side is NODUPLICATES)'
    else: r='MISSING home=%s caller=%s'%(kh,kc)
    C[r.split(' home')[0]]+=1
    out.append('\t'.join([h,c,sel,sym,kh,kc,r]))
open(FL+'/N2_JOIN.tsv','w').write('home\tcaller\tn2_selection_home_caller\tsymbol\tcensus_home\tcensus_caller\tjoin\n'+'\n'.join(out)+'\n')
print(C)

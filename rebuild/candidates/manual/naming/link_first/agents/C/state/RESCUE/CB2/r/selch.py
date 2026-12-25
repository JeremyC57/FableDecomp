# selch.py KIT.. : homes whose own function goes from strong to pick-any or back (renamed homes too); each strong -> pick-any needs a HOME_CHANGE.tsv line and A's MAY list
import re,sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2/r/'; src=open(L+'selfdef.py').read(); ns={}; exec('import os,struct\n'+src[src.index('def kinds'):src.index('hs={}')],ns); kinds=ns['kinds']
hs={q[0]:q[1] for q in (l.split('\t') for l in open(S+'/wt_cb2_h/rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>1}
for K in sys.argv[1:]:
    R=L+K+'/'; rows=open(R+'in.txt').read().split(); N={q[0]:q[2] for q in (l.rstrip('\n').split('\t') for l in open(R+'HAND0.tsv')) if len(q)>2} if os.path.exists(R+'HAND0.tsv') else {}; E=dict(re.findall(r'(?m)^([0-9a-f]{8}) EQUAL (\S+)',open(R+'try.out',errors='replace').read()))
    p=S+'/lanes/CB2/extra/%s/HOME_CHANGE.tsv'%K; hc={l.split('\t')[0] for l in open(p)} if os.path.exists(p) else set(); O={q[0]:q[1] for q in (l.rstrip('\n').split('\t') for l in open(R+'HAND0.tsv')) if len(q)>2} if os.path.exists(R+'HAND0.tsv') else {}; n=0
    for a in rows:
        t=open(R+'e/%s.cpp'%a,encoding='latin-1').read(); m=re.search(r'(?m)^#include "\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',t); o=R+'e/%s.obj'%a
        if m and os.path.exists(R+'e/%s.obj'%m[1]) and m[1] in rows: o=R+'e/%s.obj'%m[1]
        hk=kinds(R+'cmp/%s.head.obj'%a); nk=kinds(o); lf=re.search(r'^// Leaf:\s*(\S+)',t,re.M); new=N.get(a) or hs.get(a) or E.get(a) or (lf[1] if lf else ''); old=O.get(a) or hs.get(a) or new
        h,k=hk.get(old),nk.get(new)
        if h!=k and not(h is None and k is None): print(K,a,h,'->',k,'line' if a in hc else 'NO LINE',new[:90]); n+=1
    print(K,'changes',n)

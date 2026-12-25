"""sel_scan.py KIT...: rows of kits in CB4's lane whose own function goes strong -> pick-any (gate step 7d) before the build: qk/KIT/c/ROW.n.obj against homeobj/ROW.obj or b/*/ROW.head.obj.
ASK = no template, no deleting destructor, not on A's MAY list; LINE = on the list but in/KIT/HOME_CHANGE.tsv has no line; NOOBJ = not compared."""
import os,re,sys,glob
S=os.environ['S']; C=S+'/lanes/CB4/'; exec(open(S+'/lanes/CB1/v12/sm/sel.py').read().split('for l in open(M')[0])
R=S+'/wt_cb1/'; may=set(re.findall(r"'([0-9a-f]{8})'",open(R+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py').read()))
old={}
for l in open(R+'rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.split('\t')
    if len(q)>1: old.setdefault(q[0],q[1])
P={os.path.basename(x)[-12:-4]:x for x in glob.glob(R+'rebuild/src/compiled/*/*/*.cpp')}
def leaf(a):
    if a not in old and a in P:
        m=re.search(r'// Leaf: (\S+)',open(P[a],encoding='latin1').read())
        if m: old[a]=m[1]
for K in sys.argv[1:]:
    if not os.path.exists(C+'in/%s/rows.txt'%K): print(K,'no rows.txt'); continue
    rows=open(C+'in/%s/rows.txt'%K).read().split(); p=C+'in/%s/HOME_CHANGE.tsv'%K; have=open(p).read() if os.path.exists(p) else ''; n=no=0
    for a in rows:
        leaf(a)
        f=C+'qk/%s/c/%s'%(K,a); h=[x for x in [C+'homeobj/%s.obj'%a]+glob.glob(C+'b/*/_work/obj/%s.head.obj'%a)+[C+'q/%s.h.obj'%a] if os.path.exists(x)]
        if not os.path.exists(f+'.n.obj') or not h: no+=1; print(K,a,'NOOBJ','new' if not os.path.exists(f+'.n.obj') else 'head'); continue
        t=open(f+'.cpp',encoding='latin1').read() if os.path.exists(f+'.cpp') else ''; m=re.search(r'// Leaf: (\S+)',t); N=sels(f+'.n.obj'); O=sels(h[0]); new=m[1] if m else old.get(a)
        x,y=O.get(old.get(a)),N.get(new)
        if not x or not y: print(K,a,'NONAME','head' if not x else 'new',(old.get(a) if not x else new) or '-')
        if y and y[0]=='comdat' and y[1]!=1 and x and (x[0]=='plain' or x[1]==1):
            if new.startswith(('??_G','??_E')) or '?$' in new.split('@@')[0]: n+=1; continue
            print(K,a,'ASK' if a not in may else ('ok' if a in have else 'LINE'),new[:120])
    print(K,len(rows),'rows; by nature',n,'not compared',no)

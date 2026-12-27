import os,sys,re,glob
L=os.environ['L']; exec(open(L+'/t/homechg.py').read().split("old={")[0].replace("K,O,N=sys.argv[1:4]",""))
D=L+'/v12/ct/'; old={l.split('\t')[0]:l.split('\t')[1] for l in open(R+'/rebuild/oracles/self_symbols.tsv')}
for f in sorted(glob.glob(D+'src/*.cpp')):
    a=os.path.basename(f)[:8]; s=open(f,encoding='latin-1').read(); m=re.search(r'// Leaf: (\S+)',s)
    leaf=m[1]; g=(glob.glob(f'{R}/rebuild/src/compiled/*/*/*_{a}.cpp') or [None])[0]
    if not g: continue
    t=open(g,encoding='latin-1').read(); ol=re.findall(r'// Leaf: (\S+)',t)
    o=old.get(a) or (ol and ol[0]) or leaf
    try: x=sel(D+'obj_old/'+a+'.obj',o); y=sel(D+'obj/'+a+'.obj',leaf)
    except Exception as e: x=y=str(e)[:40]
    if x!=y or o!=leaf: print(a,x,'->',y,'' if o==leaf else 'was '+o[:90])

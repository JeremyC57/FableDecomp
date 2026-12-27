# cmpown.py TAG ROW.. : v/ROW_TAG.obj against v/ROW_h.obj (HEAD's text): the biggest function by code, then the two copies
import sys,os,subprocess,re
sys.argv,av=['x',''],sys.argv; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); import tri
def fn(o): return [(int(m[2]),m[1]) for m in re.finditer(r'(?m)^(\S+.*) (\d+) \[',tri.leafs(o)) if not m[1].startswith('??_7')]
tag=av[1]; OWN={'005e38c0':'?Insert@','005e36b0':'?push_back@','005e3c60':'?resize@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXI@Z','005e2100':'??$__unguarded_partition@','005e1020':'??$swap@'}; GR=os.environ.get('GR','').split(); fl=tri.tl.flags; tri.tl.flags=lambda a: fl(a)+(['/Gr'] if a in GR and CUR[0]!='h' else []); CUR=['h']
for a in av[2:]:
    h=tri.A+'v/%s_h'%a
    if not os.path.exists(h+'.obj'): open(h+'.cpp','w',encoding='latin-1').write(tri.src(a)); print(tri.cc(h+'.cpp',h+'.obj',a),end='')
    CUR[0]='n'; c=tri.A+'v/%s_%s'%(a,tag); e=tri.cc(c+'.cpp',c+'.obj',a)
    if e or not os.path.exists(c+'.obj'): print(a,'COMPILE',e); CUR[0]='h'; continue
    n=tri.SELF.get(a,''); H=dict((y,x) for x,y in fn(h+'.obj')); N=dict((y,x) for x,y in fn(c+'.obj'))
    if not N: print(a,'EMPTY OBJECT'); continue
    CUR[0]='h'; m=n if n in N else [y for y in N if y.startswith(OWN[a])][0] if a in OWN else max((x,y) for y,x in N.items() if not re.match(r'\?\?[014_]',y) or a=='005e0e20')[1]
    k=n if n in H else ([y for y in H if y.startswith(OWN[a])]+[0])[0] if a in OWN and [y for y in H if y.startswith(OWN[a])] else max((x,y) for y,x in H.items())[1]
    d=lambda o,s: re.sub(r'(?m)^==.*$','',subprocess.run(['python3',tri.L+'/tools/objdis.py',o,re.escape(s)],capture_output=True,text=True,stdin=subprocess.DEVNULL).stdout)
    x,y=d(h+'.obj',k),d(c+'.obj',m)
    print(a,H.get(k),N.get(m),'SAME' if x==y and x.strip() else 'DIFF',m[:90],'| dtor',tri.cmp(tri.DT,tri.A+'e/00450bba.obj',c+'.obj') if tri.DT in N else '-','| assign',tri.cmp(tri.AS,tri.A+'e/00471a09.obj',c+'.obj') if tri.AS in N else '-',flush=True)

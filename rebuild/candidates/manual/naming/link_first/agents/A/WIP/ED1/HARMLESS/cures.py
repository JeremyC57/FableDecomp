"""cures.py : (worktree with the E1_TYPED_1 texts) A force-inline, B declared only, C extern template, on the three clear rows: size of the map's clear, is the tree's clear still in the object"""
import os,sys,re,subprocess,glob,struct,json
W=os.environ['W']; L=os.environ['L']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
T=W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'; H='rebuild/include/stlport/fable_map.h'; E={v[0][0]:s for s,v in json.load(open(os.environ['KEEP']+'/CLEAR_1/emitters.json')).items()}
h0=open(H).read(); o='''#else
    void clear() {
        if(_M_node_count!=0) {'''; assert h0.count(o)==1
def size(p,s):
    D=open(p,'rb').read(); S,y=coff(p); v=[x for x in y.values() if x['name']==s and x['sec']>0]
    return struct.unpack_from('<I',D,20+40*(v[0]['sec']-1)+16)[0] if v else None
try:
    for a in('006daec0','00801570','008015b0'):
        f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t0=open(f).read(); leaf=re.search(r'^// Leaf: (\S+)',t0,re.M)[1]; g=subprocess.run([sys.executable,os.environ['KEEP']+'/fl.py',a],capture_output=True,text=True).stdout.split()
        m=re.search(r'^template void std::map<(.*)>::clear\(\);',t0,re.M); K,V=re.match(r'(.*?), (.*?), std::less',m[1]).groups()
        tree='std::_Rb_tree<%s, std::pair<%s const, %s >, std::_Select1st<std::pair<%s const, %s > >, std::less<%s >, std::allocator<std::pair<%s const, %s > > >'%(K,K,V,K,V,K,K,V)
        for n in('as it is','A force-inline','B declared only','C extern template'):
            t,h=t0,h0
            if n[0]=='A': h=h0.replace(o,o.replace('    void clear()','    __forceinline void clear()'))
            if n[0]=='B': t=t0.replace('#define FABLE_RETAIL_STLP_MAP\n','#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE\n')
            if n[0]=='C': t=t0.replace(m[0],'extern template void %s::clear();\n%s'%(tree,m[0]))
            open(H,'w').write(h); open(f,'w').write(t); x=L+'/cure.obj'
            if os.path.exists(x): os.remove(x)
            r=subprocess.run(['timeout','90','nice','-n','10',sys.executable,'-I',T,f,x]+g,capture_output=True,text=True); e=re.findall(r'(?:error|warning) C\d+[^\n]*',r.stdout+r.stderr)
            print(a,n,'| map clear',size(x,leaf) if os.path.exists(x) else 'no object','| tree clear',size(x,E[a]) if os.path.exists(x) else '-','|',e[0][:150] if e else '',flush=True)
        open(f,'w').write(t0)
finally: open(H,'w').write(h0); open(f,'w').write(t0)

import sys,os,shutil,subprocess; S=os.environ['S']; W=os.environ['W']; sys.path.insert(0,S+'/keep/ED6'); import fcmp
open('/tmp/r1','w').write('00675e20\n'); r='rebuild/src/compiled/00/67/CCreatureDef_Transfer_00675e20.cpp'; h='rebuild/include/engine/CPersistTraits.h'
base=open(S+'/oc/t675.umzY/c/r_00675e20.cpp').read(); A='#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY\n'; assert base.count(A)==1
H=open(W+'/'+h,encoding='latin1').read(); a='''template<> class CPersistTraits<bool> {
public:
    bool DefaultVal;
'''; assert H.count(a)==1
H2=H.replace(a,a+'''#ifdef FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS_CTOR
    CPersistTraits() : DefaultVal() {}
#endif
''')
NI='#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_BINARYIN_NOINLINE\n'; CT='#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS_CTOR\n'
V={'main':base,'ctor':base.replace(A,A+CT),'noinline':base.replace(A,A+NI),'both':base.replace(A,A+CT+NI)}
HO={'K':'00431020','J':'00431102','_N':'0043314a'}
for n,t in V.items():
    d='w/t6_'+n; shutil.rmtree(d,ignore_errors=True); os.makedirs(d+'/'+os.path.dirname(r)); os.makedirs(d+'/'+os.path.dirname(h)); open(d+'/'+r,'w').write(t); open(d+'/'+h,'w',encoding='latin1').write(H2)
    q=subprocess.run(['python3','-B','sample.py','/tmp/r1',d,d+'/on'],capture_output=True,text=True)
    if q.stdout.strip(): print(q.stdout[-400:])
    F=fcmp.f(d+'/on/obj/00675e20.obj'); G=fcmp.f('w/ref/hd/obj/00675e20.obj'); k=[x for x in F if x.startswith('?Transfer@CCreatureDef')][0]; ref={x for v in F.values() for _,x in v[3]}
    print('==',n,'own',F[k][1],'equal HEAD',F[k][1:]==G[k][1:])
    for x,v in F.items():
        if x.startswith('??$Transfer@') or 'TransferBinaryIn@' in x or 'EBOOL' in x: print('   ',x[:58],v[:2],'REF' if x in ref else 'unref')
    for T,o in HO.items():
        x=[x for x in F if x.startswith('??$Transfer@%s@'%T)][0]; R=fcmp.f('w/ref/hd/obj/%s.obj'%o)[x]; print('   home',o,R[1],'copy',F[x][1],'same targets',[y for _,y in F[x][3]]==[y for _,y in R[3]])

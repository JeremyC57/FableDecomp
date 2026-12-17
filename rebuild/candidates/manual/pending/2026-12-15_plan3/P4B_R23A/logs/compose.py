import sys,os,glob
P=sys.argv[1]
sys.path.insert(0,os.environ['LTC'])
from objeq_rename import coff
HDR={'00680750':'the shared stlport std::pair and the engine comparator header (CVectorMap.h, CKeyPairCompareLess)',
     '00a5a580':'std::less<float> of the shared stlport header (the local SFloatLess model is retired)',
     '00a20750':'CNavigatorAStar::CAStarState* and CAStarStateTotalGreaterThan of engine/CNavigatorAStar.h (its SEARCH_PASS23 opt-in set, as the landed CNavigatorAStar rows use it)'}
for a in sys.argv[2:]:
    f=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]
    L=open(f).read().split('\n'); hdr=[]
    for l in L:
        if l.startswith('//'): hdr.append(l)
        else: break
    secs,syms=coff(P+'/n_%s.obj'%a)
    ns=[s['name'] for s in syms.values() if s['cls']==2 and s['name'].startswith('??$__adjust_heap')][0]
    out=[]; leaf=False
    for l in hdr:
        if l.startswith('// Leaf:'): out.append('// Leaf: '+ns); leaf=True
        else: out.append(l)
    if not leaf: out.insert(1,'// Leaf: '+ns)
    out.append('// PLAN5 round 23 (agent B, kit P4B_R23A): the local stand-in models above are retired. The row is the STLport 4.6 _heap.c')
    out.append('//   __adjust_heap by explicit instantiation (FABLE_RETAIL_STLP_DECAL_HEAP body; /Gr makes it __fastcall) on')
    out.append('//   '+HDR[a]+'.')
    out.append('//   Its own spelling is the ??$__adjust_heap one its STLport callers bind; leaf COMDAT equal to HEAD under the __push_heap')
    out.append('//   pair; the __push_heap is emitted out of line as in retail (callee address in the header comment).')
    open(f,'w').write('\n'.join(out)+'\n'+open(P+'/%s.body'%a).read())
    print(a,f)

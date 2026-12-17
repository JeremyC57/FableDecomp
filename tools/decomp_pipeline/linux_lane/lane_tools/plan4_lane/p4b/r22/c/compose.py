import sys,os,glob
P=sys.argv[1]
sys.path.insert(0,os.environ['LTC'])
from objeq_rename import coff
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
        elif l.startswith('// Layout:'): out.append(l); out.append('// (HEAD stand-in, retired below.)')
        else: out.append(l)
    if not leaf: out.insert(1,'// Leaf: '+ns)
    out.append('// PLAN5 round 22 (agent B, kit P4B_R22C): the local SPair / SLess / FableHeap pair and comparator models are retired. The')
    out.append('//   row is the STLport 4.6 _heap.c __adjust_heap by explicit instantiation (FABLE_RETAIL_STLP_DECAL_HEAP body; /Gr makes it __fastcall)')
    out.append('//   on the shared stlport std::pair and the engine comparator header (CVectorMap.h / CKeyPairCompareGreater.h). Its own spelling is the')
    out.append('//   ??$__adjust_heap one its partial_sort and sort_heap callers bind; leaf COMDAT equal to HEAD under the __push_heap pair; the __push_heap')
    out.append('//   is emitted out of line as in retail (callee address in the header comment).')
    open(f,'w').write('\n'.join(out)+'\n'+open(P+'/%s.body'%a).read())
    print(a,f)

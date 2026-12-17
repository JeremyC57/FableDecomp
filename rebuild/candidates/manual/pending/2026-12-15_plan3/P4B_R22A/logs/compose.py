import sys,os,re,glob
# compose.py PROBE_DIR row...: rewrite each row source in the worktree (cwd) = HEAD comment header (Leaf line = full spelling) + note + probe body
P=sys.argv[1]
sys.path.insert(0,os.environ['LTC'])
from objeq_rename import coff
NOTE={'1':'STLP_HEAP + STLP_SORT_HEAP_BODY: __pop_heap out of line (its pick-any COMDAT here is byte-identical to the landed callee row\'s)',
      '0':'STLP_SORT_HEAP_BODY: __pop_heap / __pop_heap_aux / pop_heap inline over the out-of-line __fastcall __adjust_heap (declared only)'}
for a in sys.argv[2:]:
    f=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]
    L=open(f).read().split('\n'); hdr=[]
    for l in L:
        if l.startswith('//'): hdr.append(l)
        else: break
    secs,syms=coff(P+'/n_%s.obj'%a)
    ns=[s['name'] for s in syms.values() if s['cls']==2 and s['name'].startswith('??$sort_heap')][0]
    body=open(P+'/%s.body'%a).read()
    heap='1' if 'FABLE_RETAIL_STLP_HEAP\n' in body else '0'
    out=[]; leaf=False
    for l in hdr:
        if l.startswith('// Leaf:'): out.append('// Leaf: '+ns); leaf=True
        else: out.append(l)
    if not leaf: out.insert(1,'// Leaf: '+ns)
    out.append('// PLAN5 round 22 (agent B, kit P4B_R22A): the local element / comparator / heap-helper models are retired. The row is the STLport')
    out.append('//   4.6 sort_heap template by explicit instantiation on the shared headers (%s),'%NOTE[heap])
    out.append('//   as the NF87 row 0x00AF3770; its own spelling is the ??$ template one its partial_sort caller binds. Leaf COMDAT equal to HEAD.')
    open(f,'w').write('\n'.join(out)+'\n'+body)
    print(a,f)

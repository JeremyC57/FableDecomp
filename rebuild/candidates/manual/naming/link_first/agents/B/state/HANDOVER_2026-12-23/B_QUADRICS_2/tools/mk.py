"""mk.py: writes thin/ of B_QUADRICS_2 from w2/un (I = unit 1, J3 = unit 2), w2/qa, w2/qb and HEAD's text"""
import re,glob
R='LANEROOT/p9_b6/'; K=R+'k80/'
def head(a): return open(glob.glob(R+f'wt3/rebuild/src/compiled/*/*/*_{a}.cpp')[0],encoding='utf-8',newline='').read().replace('\r','')
def W(a,t): open(K+f'thin/{a}.cpp','w',newline='').write(t.rstrip('\n')+'\n')
U1='../src/compiled/00/ac/QuadricOptimiserInternalsCOptimisedPrimitive_ComputeContraction_00ac92c0.cpp'
U2='../src/compiled/00/ac/QuadricOptimiserInternalsCOptimisedPrimitive_Initialise_00aca830.cpp'
KIT='B_QUADRICS_2 (2026-12-23)'
# unit 1
t=open(R+'w2/un/I.cpp').read(); i=t.index('// Unit: this file is also'); j=t.index('// CArray: the plain indexer')
t=t[:i]+'''// Unit: this file is also the source of the thin rows 0x00AC6CE0 (CQuadric::Clear), 0x00AC6D50 (EvaluateError), 0x00AC6E80 (operator+=), 0x00AC6F50
//   (COptimisedFace::RemapIndex), 0x00AC70F0 (GetInverseMatrixPart), 0x00AC7750 (ComputeOptimalVertexPlacement), 0x00AC7FF0 (GetGroupDifference),
//   0x00AC82A0 (ComputeSubContractionCost), 0x00AC8A60 (UpdateCost), 0x00AC96E0 (UpdateContractions), 0x00ACCBF0 (PerformSubContraction) and 0x00ACD960 (Optimise); all thirteen homes are strong. Retail keeps them in this unit: with Clear and operator+=
//   visible VC7.1 keeps vertex1's offset in edx across both calls and hoists the quadric loop's count, and with the cost function only declared it
//   indexes SubContractions again on each pass and keeps the second flag in bl (frame 0xD8). UpdateContractions keeps its counted pointer in
//   registers only with ComputeContraction and UpdateCost visible (252 bytes without, 236 with); UpdateCost its pair with insert_equal visible.
'''+t[j:]
W('00ac92c0',t)
def thin(a,u,unit,upto='#',drop=()):
    h=[]
    for l in head(a).split('\n'):
        if not l.startswith('//'): break
        if re.match(r'// (Flags:|Plan phase)',l) or any(d in l for d in drop): continue
        h.append(l)
    return h
def wthin(a,u,why,keep=None):
    h=thin(a,u,None); h=[l for l in h if keep is None or keep(l)]
    W(a,'\n'.join(h)+f'\n// {KIT}: {why} Bytes unchanged.\n#include "{u}"\n')
for a,why in (('00ac6ce0','the body is in the file of its caller 0x00AC92C0, which needs it visible; the row is that file.'),
  ('00ac70f0','the body is in the file of 0x00AC92C0, whose neighbour 0x00AC7750 calls it; the row is that file.'),
  ('00ac7750','the body is in the file of its caller 0x00AC92C0, with the two CQuadric members it needs visible; the row is that file.'),
  ('00ac8a60','the body is in the file of 0x00AC92C0, whose neighbour 0x00AC96E0 needs it visible; the row is that file, on the shared headers.'),
  ('00accbf0','the body is in the file of 0x00AC92C0, whose neighbours operator+= and RemapIndex it calls and needs visible; the row is that file.'),
  ('00acd960','the body is in the file of 0x00AC92C0, whose neighbour UpdateCost it calls and needs visible; the row is that file.'),
  ('00ac6f50','the body is in the file of 0x00AC92C0, whose neighbour 0x00ACCBF0 calls it and needs it visible; the row is that file.'),
  ('00ac96e0','the body is in the file of 0x00AC92C0, which it calls and needs visible; the row is that file, on the shared headers.')):
    if a!='00ac6ce0': wthin(a,U1,why)
for a in ('00ac6ce0','00ac6d50','00ac6e80','00ac7ff0','00ac82a0'):
    p=K+f'thin/{a}.cpp'; s=open(p).read().replace('B_QUADRICS_1 (2026-12-23)',KIT); open(p,'w').write(s)
# unit 2
t=open(R+'w2/un/J3.cpp').read()
note='''// Fidelity: scaffolding, not retail. Clear, operator*= and operator+= (0x00AC6CE0, 0x00AC6EF0, 0x00AC6E80) are expanded at every use here, and called in 0x00AC92C0 of
//   the same retail object. With their bodies in this file the homes stand twice; only declared, the row calls them (DIFFER 5737v7256). So the expansions are written as helpers.
'''
t=t.replace('// scaffolding\n',note); 
h='#define FABLE_RETAIL_STLP_VECTOR\n'; assert t.count(h)==1
import re as _r; t=_r.sub(r'// Unit: this file is also the source of the thin row 0x00AC7CB0[^\n]*\n','',t)
t=t.replace(h,'// Unit: this file is also the source of the thin rows 0x00AC7CB0 (GetFaceNormal) and 0x00AC9A60 (FindAdjacentFaces). Initialise and FindAdjacentFaces need the body of GetFaceNormal 0x00AC7CB0 visible (7272 and 743 bytes with it only declared).\n'+h)
a='extern template QuadricOptimiserInternals::CContractionReference&'; i=t.index(a)
t=t[:i]+'// operator[] of the vertices\' contraction map is the landed 0x00AD64C0; built here the body has 169 bytes and is no copy of it.\n'+t[i:]
W('00aca830',t)
wthin('00ac7cb0',U2,'the body is in the file of 0x00ACA830, which needs it visible; the row is that file.')
wthin('00ac9a60',U2,'the body is in the file of 0x00ACA830: both need GetFaceNormal visible, and expand or call the one body; the row is that file.')
# callers
t=open(R+'w2/qa/thin/00acdb80.cpp').read()
W('00acdb80',t); W('00aca5f0',open(R+'w2/qb/thin/00aca5f0.cpp').read())
s=open(K+'thin/00accbf0.cpp').read(); i=s.index('// Debt (R3'); j=s.index('// B_QUADRICS_2',i); s=s[:i]+s[j:]
s=s.replace('// Fidelity: same-TU strong definitions of 0x00AC6E80 (CQuadric::operator+=) and 0x00AC6F50 (COptimisedFace::RemapIndex) (retail\n//   TU-mates, GOTCHAS nf96a)','// Unit: 0x00AC6E80 (CQuadric::operator+=) and 0x00AC6F50 (COptimisedFace::RemapIndex) stand in the same file (retail\n//   TU-mates, GOTCHAS nf96a)').replace('without the +=\n//   copy 8 masked differences, without the RemapIndex copy 4; a copy of operator*=','without the +=\n//   body 8 masked differences, without RemapIndex 4; a body of operator*=')
open(K+'thin/00accbf0.cpp','w').write(s)
# 00ad04e0: reserve passes the vector's own pointers, so the instance is over CGroup*
t=head('00ad04e0'); a='''template CGroup* std::vector<CGroup>::_M_allocate_and_copy<const CGroup*>(
    unsigned int n, const CGroup* first, const CGroup* last);'''; assert a in t
t=t.replace(a,'''template CGroup* std::vector<CGroup>::_M_allocate_and_copy<CGroup*>(
    unsigned int n, CGroup* first, CGroup* last);''').replace('_M_allocate_and_copy(unsigned int n, const CGroup* first, const CGroup* last)','_M_allocate_and_copy(unsigned int n, CGroup* first, CGroup* last)')
W('00ad04e0',t)

# 00ad4010 / 00aca5f0: _M_allocate_and_copy is a protected member (as 0x00AD04E0 has it)
t=head('00ad4010'); a="""    template <class _ForwardIterator>
    _Tp* _M_allocate_and_copy(size_type __n, _ForwardIterator __first, _ForwardIterator __last);   // 0x00AD04E0
"""; assert t.count(a)==1
W('00ad4010',t.replace(a,'protected:\n'+a+'public:\n'))
s=open(K+'thin/00aca5f0.cpp').read(); a="""    template <class _ForwardIterator>
    _Tp* _M_allocate_and_copy("""; assert s.count(a)==1; s=s.replace(a,'protected:\n'+a)
b="""        return __result;
    }
    void reserve(size_type __n);"""; assert s.count(b)==1,s.count(b); s=s.replace(b,b.replace('    void reserve','public:\n    void reserve'))
i=s.index('two out-of-line vector members are'); 
open(K+'thin/00aca5f0.cpp','w').write(s)

import re,glob
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CPPFORM_1/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/rebuild/src/compiled/00/76/'
s=open(K+'shp/d.cpp',encoding='latin-1').read(); s=s[s.index('#define FABLE_RETAIL_NSHAPE_COPY_PICKANY'):]
def cut(a,b):
    global s
    i=s.index(a); j=s.index(b,i); s=s[:i]+s[j:]
cut('// Fidelity: FableWin and Ego_d agree','namespace NShape {')
cut('// Fidelity: same-TU strong definition of 0x00763060','void FABLE_FASTCALL FractureShape')
s=''.join(l for l in s.splitlines(1) if not l.startswith(('// Full shared shape','// Leaf:','// Flags:','// Inline-budget: retail expands')))
cut('// NF397 (T3','#define FABLE_RETAIL_NSHAPE_DESTROY_AUX_PICKANY')
cut('// Inline-budget: the deleting destructor 0x00765370','inline NShape::CClosedShapeBase::~')
cut('// Inline (NF540','inline NShape::CShape::~')
s=s.replace('#include "stlport/fable_algorithm.h"\ninline','#include "stlport/fable_algorithm.h"\n\ninline')
s=s.replace('bool __fastcall Is','bool FABLE_FASTCALL Is')
H='''// NShape::CBasicShape::UpdateSubdivisions() -- cut the shape into convex pieces and keep a triangle shape for each
// Leaf: ?UpdateSubdivisions@CBasicShape@NShape@@UAEXXZ
// Flags: /Gr
// Inline-budget: a specialization of std::__uninitialized_fill_n with FABLE_FORCEINLINE -- _M_insert_overflow of vector<C3DVector> has the fill expanded in retail.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007634E0, 627 bytes; slot of the class tables of the shapes.
// This is a part of tc_geometric_shapes.cpp: seven rows, in the order of the source lines of FableWin.pdb. The other six rows include it.
//   0x00760020 IsLineIntersectingWithOthersInList (lines 82-128)     0x00760190 IsTriangleWithPointsInside (132-185)     0x00763060 FractureShape (189-293)
//   0x007634E0 UpdateSubdivisions (845-882)     0x00761B90 constructor of CSubdivisionTriangle (887-890)     0x00761BD0 its destructor (894-896)
//   0x00765370 its deleting destructor, which the compiler writes beside the class table
// FractureShape stands in front of its caller: with a declaration alone UpdateSubdivisions has 639 bytes for 627.
// ~CShape and ~CClosedShapeBase are inline: the headers only declare them, and every file that needs them has the empty body.
// __destroy_aux for the counted triangle pointers is a pick-any copy of 0x00764EE0 (engine/NShape_STLHelpers.h).
'''
open(K+'e/007634e0.cpp','w',encoding='latin-1').write(H+s.rstrip('\n')+'\n')
inc='#include "../src/compiled/00/76/NShapeCBasicShape_UpdateSubdivisions_007634e0.cpp"\n'
def old(a):
    t=open(glob.glob(W+'*_%s.cpp'%a)[0],encoding='latin-1').read(); return [l for l in t.split('\n') if l.startswith('//')]
IN='// The function stands in the file of UpdateSubdivisions 0x007634E0, which is included here and has all of the text.\n'
for a in ('00760020','00760190'):
    h=[l for l in old(a) if not l.startswith('// Inline-budget')]
    open(K+'e/%s.cpp'%a,'w',encoding='latin-1').write('\n'.join(h)+'\n'+IN+inc)
leaf=lambda a:[l for l in old(a) if l.startswith('// Leaf')][0]+'\n'
open(K+'e/00763060.cpp','w').write('// NShape::FractureShape(test_shape, circ, convex_shapes, concave_shapes) -- cut one triangle off the shape, or turn the order of its points around when none can be cut\n'+leaf('00763060')+'// Flags: /Gr\n// Retail: Fable.exe (TLC, VC7.1) @ 0x00763060, 1146 bytes. Name: FableWin.pdb; tc_geometric_shapes.cpp 189-293.\n// Callees: IsLineIntersectingWithOthersInList 0x00760020, IsTriangleWithPointsInside 0x00760190, functions of vector<C3DVector> and of vector<vector<C3DVector> >.\n'+IN+inc)
open(K+'e/00761b90.cpp','w').write('// NShape::CSubdivisionTriangle::CSubdivisionTriangle(owner, points) -- a closed shape over these points; then its up direction is worked out\n'+leaf('00761b90')+'''// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00761B90, 59 bytes; nothing in Fable.exe refers to it, because UpdateSubdivisions 0x007634E0 has it expanded.
// Name: stands in all three PDBs; public; tc_geometric_shapes.cpp 887-890 in FableWin.pdb. A function of a .cpp file, so strong.
// Callees: the copy constructor of vector<C3DVector> 0x006F0810, GetUpDirection 0x00760A70.
'''+IN+inc)
h=old('00761bd0'); h.insert(2,'// Flags: /Gr')
open(K+'e/00761bd0.cpp','w',encoding='latin-1').write('\n'.join(h)+'\n// tc_geometric_shapes.cpp 894-896 in FableWin.pdb.\n'+IN+inc)
h=old('00765370')[:3]; h.insert(2,'// Flags: /Gr')
open(K+'e/00765370.cpp','w').write('\n'.join(h)+'\n// The compiler writes it beside the class table; the constructor 0x00761B90 uses that table. The destructor 0x00761BD0 is expanded.\n'+IN+inc)
A=sorted(set(open(K+'in.txt').read().split())|{'00760020','00760190','00763060','007634e0','00761b90','00761bd0','00765370'}); open(K+'in.txt','w').write('\n'.join(A)+'\n'); open(K+'all.txt','w').write('\n'.join(A)+'\n'); print(len(A))

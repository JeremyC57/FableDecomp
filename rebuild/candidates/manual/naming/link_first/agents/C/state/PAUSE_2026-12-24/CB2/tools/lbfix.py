"""comments that the edits of C_LOCALBODIES_1 make wrong: row -> [(old, new)], each must occur exactly once"""
CM='// CArray::DeallocateMemory -- out of line in retail; same-TU noinline body (empty the array and free its block).\n'
RB='// Original same-module helper recovered from both PDBs and full donor; no local class model.\n'
B3='CEnginePrimitiveManagerMeshBase::Get2DAlphaMaskTexture: landed row 0x00BA9A70'
B2='CEnginePrimitiveManagerMeshBase::GetReflectionTexture: landed row 0x00BA9830'
B1='CEnginePrimitiveManagerStaticMeshesBase::SetupStaticBlocksBlankTextures: landed row 0x00BA4A40'
FULL='// %s, %s, %s; not defined here.\n'%(B3,B2,B1)
FIX={
'00ac8a60':[('z->_M_parent=y;z->_M_left=z->_M_right=0;_Rb_global<bool>','z->_M_parent=y;z->_M_left=0;z->_M_right=0;   // left first: 0x00AD45EF stores +8, then +0xC\n  _Rb_global<bool>')],
'009b5db0':[(CM,'')], '00a725d0':[(CM,'')], '00b6fa40':[(RB,'')], '00b70230':[(RB,'')],
'00b05a90':[('// ctor @0x99ebf0\n','')],
'00a3d570':[('// 0x00A3D500 resize(n, x) (out of line in retail): a same-TU noinline stand-in that, like the retail body, never\n// writes through the value reference (not graded)\n#pragma auto_inline(off)\n',''),
            ('not defined here.\n#pragma auto_inline(on)\n','not defined here.\n'),
            ('(the two-argument resize carries a same-TU noinline stand-in body, as the retail TU holds the real one)','(the two-argument resize is only declared)')],
'00a61360':[('// 0x00A61270 (same-TU body)','// 0x00A61270')],
'00ac96e0':[('// Same-TU callees (retail holds both bodies in this TU). UpdateCost follows','// Same-TU callee (retail holds both bodies in this TU). UpdateCost follows'),
            ('; ComputeContraction is a stand-in that keeps only the\n// opening Unsplit dispatch of the 0xD4-frame retail body 0x00AC92C0. Both stay out of line as in retail.\n','. It stays out of line as in retail.\n'),
            ('The two callees\n//   carry same-TU `__declspec(noinline)` bodies (UpdateCost following its retail code, a ComputeContraction stand-in): with them\n//   declaration-only,','UpdateCost\n//   carries a same-TU `__declspec(noinline)` body that follows its retail code (ComputeContraction 0x00AC92C0 is only declared): with both\n//   declaration-only,'),
            ('with the bodies visible','with that body visible')],
'00ba50a0':[],
'00a187c0':[("// Same-TU bodies of HasBoundingBoxIntersectedFromTo @ 0x00A17690 and GetPointIntersectionFromTo @ 0x00A18760 (retail's\n// TU, compiled above this function; both reproduce retail byte for byte): neither touches edx, so VC7.1 keeps `this`\n// there across the calls, as retail does.\n",
             "// Same-TU body of HasBoundingBoxIntersectedFromTo @ 0x00A17690 (retail's TU, compiled above this function; it reproduces\n// retail byte for byte): it does not touch edx, so VC7.1 keeps `this` there across the call, as retail does.\n")],
}
def fix(a,p):
    b=open(p,'rb').read().decode('latin1'); crlf='\r\n' in b; b=b.replace('\r\n','\n')
    for o,n in FIX.get(a,[]):
        assert b.count(o)==1,(a,b.count(o),o); b=b.replace(o,n)
    if a=='00ac96e0':
        import ac96fix; b=ac96fix.fix(b)
    if a=='00ba50a0':
        assert b.count(FULL)==2; b=b.replace(FULL,'// %s; not defined here.\n'%B1,1); b=b.replace(FULL,'// %s; %s; not defined here.\n'%(B2,B3),1)
    if a in('00a327e0','00a35360'):   # blank lines and the forward declaration that the removed models left
        import re; b=re.sub(r'\n{3,}(#include "engine/CCountedPointer.h"\n)\n*class CContainmentVolume;\n\n?',r'\n\n\1',b)
    if a=='00a6ff40': assert b.count('class CContainmentVolume;\n#include "engine/C3DMeshVolume.h"')==1; b=b.replace('class CContainmentVolume;\n#include','#include')
    open(p,'wb').write((b.replace('\n','\r\n') if crlf else b).encode('latin1'))

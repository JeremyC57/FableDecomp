from newtext import *
from ed import ed
S0='w/C_ONE_02'
def e(a,*s): ed(S0,a,*s,base='stage')
e('00995eb0',('''    const CRetailByteVector& bytes = *(const CRetailByteVector*)stream.Data;
    Write(bytes.GetData(), bytes.GetCount());
''','''    Write(((const CRetailByteVector*)stream.Data)->GetData(), ((const CRetailByteVector*)stream.Data)->GetCount());
'''))
R('00708a30','''CEnginePrimitiveAnimatingMesh::~CEnginePrimitiveAnimatingMesh() -- members only, in reverse order: MeshEffect, Anim, Orientation, WorldPos
Retail: Fable.exe (TLC, VC7.1) function @ 0x00708A30, length 58 bytes.
Callees: the mesh effect's virtual slot 1 when the release at +0x80 drops the count to zero, C3DAnimationInterpolator::~C3DAnimationInterpolator @ 0x004C2E90
(+0x6c), CBaseClass::~CBaseClass @ 0x0099A2E0 twice (the interpolators at +0x38 and +0x1c, the second as the tail jump).''','''
#include "rebuild_abi.h"
'''+''.join('#define FABLE_RETAIL_%s\n'%x for x in 'ANIMATED_PRIMITIVE_PASS33 C3DPOSITIONINTERPOLATOR C3DPOSITIONINTERPOLATOR_BASE C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR C3DORIENTATIONINTERPOLATOR_GENERATED_COPY_PASS23 C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23 C3DANIMATIONBLENDSTATE_TYPED_DATA CRIGHTHANDEDSET CRIGHTHANDEDSET_CTOR C3DVECTOR CIVCOUNTEDPOINTER DEF_CLASS_BASE CENGINEPRIMITIVE_ID_CTOR CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22 CCHARSTRING CWIDESTRING'.split())+'''#include "engine/CIVCountedPointer.h"
#include "engine/CRGBColour.h"
#include "engine/EEnginePrimitiveType.h"
#include "engine/C3DPositionInterpolator.h"
#include "engine/C3DOrientationInterpolator.h"
#include "engine/C3DAnimationInterpolator.h"
class CEngineMeshEffect;
#include "engine/CEnginePrimitiveAnimatingMesh.h"

CEnginePrimitiveAnimatingMesh::~CEnginePrimitiveAnimatingMesh()
{
}
''')

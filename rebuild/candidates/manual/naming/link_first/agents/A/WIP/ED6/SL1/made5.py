import glob,os; W=os.environ['W']+'/rebuild/src/compiled/'
def wr(a,t): open(glob.glob(W+'*/*/*_%s.cpp'%a)[0],'w',newline='\n').write(t)
for a,c,n,x in (('004de912','CFishingDef',124,'CFISHINGDEF'),('004e3e69','CReplaceableMeshDef',52,'CREPLACEABLEMESHDEF')):
    wr(a,'''// %s::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@%s@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 4 bytes, compiled for size.
// Name: Ego_r.pdb and FableWin.pdb; the slot of the class table that the landed constructor stores.
#define FABLE_RETAIL_%s_VIRTUAL_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_%s_PASS22
#include "fable_string.h"
#include "engine/%s.h"
#pragma optimize("s",on)
unsigned long %s::GetSizeofClass()
{
    return %d;
}
'''%(c,c,a.upper(),x,x,c,c,n))
wr('004e28b6','''// CSkeletalMorphDef::Copy(const CDefClassBase* other) -- copies the base and the list SkeletalMorphs of another CSkeletalMorphDef
// Leaf: ?Copy@CSkeletalMorphDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E28B6, 31 bytes, compiled for size.
// Name: Ego_r.pdb and FableWin.pdb; the slot of the class table that the landed constructor 0x004E2895 stores.
// Callees: CDefClassBase::operator= 0x00431F10 and vector<CDefString>::operator= 0x0046078C, both out of line.
// Shape: the two assignments stand in Copy itself. Written as `*this = *other` the compiler makes an assignment of the class and only jumps to it (5 bytes), as in
//   the rows of the classes that have such a function in Fable.exe (0x004DFFBE).
#define FABLE_RETAIL_CSKELETALMORPHDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "engine/CSkeletalMorphDef.h"
#pragma optimize("s",on)
void CSkeletalMorphDef::Copy(const CDefClassBase* other)
{
    CDefClassBase::operator=(*other);
    SkeletalMorphs = static_cast<const CSkeletalMorphDef*>(other)->SkeletalMorphs;
}
''')
E='''#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CIENGINE_INHERITED_VALIDATE
#define FABLE_RETAIL_CIENGINE_CTOR
#define FABLE_RETAIL_CIENGINE_INLINE_DTOR
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#define FABLE_RETAIL_CENGINE_TYPED_MEMBERS
#include "fable_string.h"
#include "engine/CInitBaseClass.h"
#include "engine/CEngine.h"

'''
wr('00b23990','''// CEngine::Release() -- deletes the engine through its virtual destructor (slot 0)
// Leaf: ?Release@CEngine@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B23990; slot 3 of the class table 0x012A0F3C.
// Name: Ego_r.pdb and FableWin.pdb.
'''+E+'''void CEngine::Release()
{
    delete this;
}
''')
wr('00b23d80','''// CEngine::StartStaticMapUpdatePass(const CWideString&, long, const CStaticMapGenerationVisibiilityInfo&, const CArray<CCharString>&) -- empty in the retail game
// Leaf: ?StartStaticMapUpdatePass@CEngine@@UAEXABVCWideString@@JABVCStaticMapGenerationVisibiilityInfo@@ABV?$CArray@VCCharString@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B23D80, `ret 10h`; slot 38 of the class table 0x012A0F3C.
// Name: Ego_r.pdb and FableWin.pdb ("Visibiility" is the spelling of the PDBs).
'''+E+'''void CEngine::StartStaticMapUpdatePass(const CWideString&, long, const CStaticMapGenerationVisibiilityInfo&, const CArray<CCharString>&)
{
}
''')

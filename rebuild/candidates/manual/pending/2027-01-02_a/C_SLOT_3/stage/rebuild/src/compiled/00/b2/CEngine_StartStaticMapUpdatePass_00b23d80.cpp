// CEngine::StartStaticMapUpdatePass(const CWideString&, long, const CStaticMapGenerationVisibiilityInfo&, const CArray<CCharString>&) -- empty in the retail game
// Leaf: ?StartStaticMapUpdatePass@CEngine@@UAEXABVCWideString@@JABVCStaticMapGenerationVisibiilityInfo@@ABV?$CArray@VCCharString@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B23D80, `ret 10h`; slot 38 of the class table 0x012A0F3C.
// Name: Ego_r.pdb and FableWin.pdb ("Visibiility" is the spelling of the PDBs).
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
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

void CEngine::StartStaticMapUpdatePass(const CWideString&, long, const CStaticMapGenerationVisibiilityInfo&, const CArray<CCharString>&)
{
}

// CEnginePrimitiveRenderer::AddRepeatedZSprite(const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc) -- ask the manager of the repeated z sprites
// Leaf: ?AddRepeatedZSprite@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B32FF0, `ret 8`: this->RepeatedZSpriteManager (+0x298)->AddRepeatedZSprite 0x00BABA70 (hidden result, desc).
// Name: Ego_r.pdb and FableWin.pdb; the twin for static meshes is 0x00B32F70. The catalog's label (a script predicate) is wrong: no such class has a member at +0x298.
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_ADDREPEATEDZSPRITE
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_CLASS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"

CEnginePrimitiveHandle CEnginePrimitiveRenderer::AddRepeatedZSprite(const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc)
{
    return RepeatedZSpriteManager->AddRepeatedZSprite(desc);
}

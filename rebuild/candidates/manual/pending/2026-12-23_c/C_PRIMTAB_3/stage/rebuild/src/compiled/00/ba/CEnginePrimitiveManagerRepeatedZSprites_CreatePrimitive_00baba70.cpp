// CEnginePrimitiveManagerRepeatedZSprites::AddRepeatedZSprite(const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc) -- make a primitive for repeated
//   z sprites, fill it from the description, hand it to the scene and return its handle
// Leaf: ?AddRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSprites@@QAE?AVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BABA70. Name: Ego_r.pdb and FableWin.pdb.
// Callees: operator new 0x00BFEA1A, CEngineInternalPrimitiveBase(0x2b, 0x10) 0x00B8FF00, the handle's base 0x0099A2D0 / 0x0099A2E0, UpdateRepeatedZSprite 0x00BAA780,
//   CEnginePrimitiveManager::AddPrimitive 0x00BACDD0. Class tables 0x012A524C (the primitive) and 0x0122F598 (the handle).
#include <stddef.h>
void* __cdecl operator new(size_t);   // 0x00BFEA1A

#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_CLASS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_ADDREPEATEDZSPRITE
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_CTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_SETDATA_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"

CEnginePrimitiveHandle CEnginePrimitiveManagerRepeatedZSprites::AddRepeatedZSprite(const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc)
{
    CEngineInternalPrimitiveRepeatedZSprite* primitive = new CEngineInternalPrimitiveRepeatedZSprite;
    CEnginePrimitiveHandle handle;
    handle.SetData(primitive);
    UpdateRepeatedZSprite(handle, desc);
    AddPrimitive(*primitive, 1);
    return handle;
}

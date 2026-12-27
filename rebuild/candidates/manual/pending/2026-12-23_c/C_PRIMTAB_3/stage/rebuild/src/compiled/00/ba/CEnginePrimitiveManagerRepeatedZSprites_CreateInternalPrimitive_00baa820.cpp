// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerRepeatedZSprites@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// NF557 (2026-11-30, NF554-1 slot-named row): the manager onto engine/CEnginePrimitiveManagerRepeatedZSprites.h (declaration line 56, virtual, slot 1) with the PDB
//   parameter enum from engine/EEnginePrimitiveType.h; Ego_r.pdb / FableWin.pdb
//   ?CreateInternalPrimitive@CEnginePrimitiveManagerRepeatedZSprites@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z. Second check (NF542-2): Ego_r's
//   twin calls operator new then ??0CEngineInternalPrimitiveBase@@QAE@JK@Z at the same points. The primitive class is the shared
//   engine header since C_PRIMTAB_3 (it was a row-local model). Was the row-local non-virtual ?CreateInternalPrimitive@CEnginePrimitiveManagerRepeatedZSprites@@QAEPAVCEngineInternalPrimitiveBase@@J@Z.
// CEnginePrimitiveManagerRepeatedZSprites::CreateInternalPrimitive(EEnginePrimitiveType type) -- allocate and construct a repeatedzsprite primitive (0x94 bytes: base type 0x2b, flags 0x10, the words at +0x48..+0x70 cleared); null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BAA820.
// Callees: operator new @ 0x00BFEA1A (non-throwing), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @ 0x00B8FF00 (0x2b, 0x10). Vtable 0x012A524C =
// CEngineInternalPrimitiveRepeatedZSprite (rtti-vtables.tsv). Shape: no type test; the zero register edi clears the words after the base constructor; `this` is unused. The two words at +0x48/+0x4c are stored before the vtable, the four at +0x64..+0x70 after (VC7.1 schedules the vtable among the init-list stores).
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_CLASS
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_CTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerRepeatedZSprites::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    return new CEngineInternalPrimitiveRepeatedZSprite;
}

// Leaf: ?CreateInternalPrimitive@CEngineLightingManager@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// NF557 (2026-11-30, NF554-1 slot-named row): the manager onto engine/CEngineLightingManager.h (declaration line 184, virtual, slot 1;
//   FABLE_RETAIL_CENGINELIGHTINGMANAGER) with the PDB parameter enum from engine/EEnginePrimitiveType.h; Ego_r.pdb / FableWin.pdb
//   ?CreateInternalPrimitive@CEngineLightingManager@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z. Second check (NF542-2):
//   Ego_r's twin 0x009B9D20 calls operator new then ??0CEngineInternalPrimitiveBase@@QAE@JK@Z twice, at the same points (`ret 4`, 99 bytes).
//   The two primitive classes keep HEAD's row-local models (unchanged). Was the row-local non-virtual
//   ?CreateInternalPrimitive@CEngineLightingManager@@QAEPAVCEngineInternalPrimitiveBase@@J@Z.
// CEngineLightingManager::CreateInternalPrimitive(long type) -- allocates the lighting manager's internal primitive for its two types: a point light (type 15, 0x70 bytes) or a shadowed spot light (type 16, 0x7C bytes); null otherwise or when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B44EB0, length 99 bytes (112 with padding).
// Callees: operator new @ 0x00BFEA1A (non-throwing), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type,
// unsigned long flags) @ 0x00B8FF00 (called with (15, 1) / (16, 1)). Vtables (rtti-vtables.tsv): 0x012A212C =
// CEngineInternalPrimitiveLight, 0x012A21A4 = CEngineInternalPrimitiveShadowedSpotLight.
// Shape: two sequential type tests (`cmp eax,0Fh ; jne` then `cmp eax,10h ; jne`) each returning a `new` whose inline
// constructor calls the base constructor and stores the derived vtable; the failed allocations and the unknown type share
// the `xor eax,eax` tail; `this` is unused (`ret 4`). Same family as the landed CEnginePrimitiveManagerSprites factory @ 0x00BACF90.
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

class CEngineInternalPrimitiveBase { public:              // engine/CEngineInternalPrimitiveBase.h (PDB, 0x48 bytes): the base constructor takes (type, flags)
    virtual void v00();
    unsigned char _pad04[0x44];                    // +0x04 .. +0x48
    CEngineInternalPrimitiveBase(long type, unsigned long flags);   // 0x00B8FF00
};

class CEngineInternalPrimitiveLight : public CEngineInternalPrimitiveBase { public:               // vtable 0x012A212C; 0x70 bytes
    unsigned char _rest48[0x28];                   // +0x48 .. +0x70 (not initialised here)
    virtual void v00();
    CEngineInternalPrimitiveLight() : CEngineInternalPrimitiveBase(15, 1) { }
};

class CEngineInternalPrimitiveShadowedSpotLight : public CEngineInternalPrimitiveBase { public:   // vtable 0x012A21A4; 0x7C bytes
    unsigned char _rest48[0x34];                   // +0x48 .. +0x7C (not initialised here)
    virtual void v00();
    CEngineInternalPrimitiveShadowedSpotLight() : CEngineInternalPrimitiveBase(16, 1) { }
};

#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#include "engine/EEnginePrimitiveType.h"
#include "engine/CEngineLightingManager.h"

CEngineInternalPrimitiveBase* CEngineLightingManager::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    if (type == ENGINE_PRIMITIVE_LIGHT)
        return new CEngineInternalPrimitiveLight;
    if (type == ENGINE_PRIMITIVE_SHADOWED_SPOT_LIGHT)
        return new CEngineInternalPrimitiveShadowedSpotLight;
    return 0;
}
// Leaf: ?IsValid@CVillageTaskTorch@@UBE_NXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Size mode: 0x0065ED9D is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKTORCH
#include "engine/CVillageTaskTorch.h"
#include "engine/CVillageTaskTorch.h"  // retyped onto the PDB layout; byte parity re-verified
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
bool CVillageTaskTorch::IsValid() const
{
    CVillageTaskTorch* task = const_cast<CVillageTaskTorch*>(this); return ((int)(((CBaseIntelligentPointer*)(reinterpret_cast<char*>(task)+8))->GetPItem())) != 0; }
// Flatten route (flatten_pilot v4, NF324): CVillageTaskTorch_IsValid -> CVillageTaskTorch::IsValid, the RTTI-placed PDB member; class model: engine/CVillageTaskTorch.h under FABLE_RETAIL_CVILLAGETASKTORCH (preamble of CCountedPointerCVillageTaskBase_CCountedPointerCVillageTaskTorch_0065da52.cpp).

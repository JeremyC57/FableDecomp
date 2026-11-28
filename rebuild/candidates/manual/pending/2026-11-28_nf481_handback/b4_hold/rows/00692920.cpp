// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
// Naming (NF481 gen): 0x004C7A10 ?PeekPlayer@CThing@@QBEABVCPlayer@@XZ (was ?dv_h2_004c7a10@@YIXPAX@Z, MEMBER)
class CPlayer;  // NF481: forward declaration
class CThing { public: CPlayer const & PeekPlayer(void) const; };  /* NF481: PDB declaration (bodiless, r3) */
void __fastcall Dest_val(void* self){ reinterpret_cast<const CThing*>(((void*)(((CBaseIntelligentPointer*)(reinterpret_cast<char*>(self)+8))->GetPItem())))->PeekPlayer(); }
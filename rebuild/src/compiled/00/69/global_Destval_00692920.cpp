// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKPLAYER
#define FABLE_RETAIL_PLAYER
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
// Leaf: ?Dest_val@@YIXPAX@Z
// Naming (WN1C wfn1, 2026-12-01): retail 0x00692920 is `add ecx,8 ; call GetPItem 0x00A01B50 ; mov ecx,eax ; jmp 0x004C7A10`, and
//   0x004C7A10 is Ego_r.pdb / FableWin.pdb ?PeekPlayer@CThing@@QBEABVCPlayer@@XZ (the thing's player through the current player manager;
//   engine/CThing.h FABLE_RETAIL_CTHING_PEEKPLAYER), so the tail call binds that spelling; was the stand-in ?dv_h2_004c7a10@@YIXPAX@Z.
//   The neighbour 0x00692930 is the same forward to the non-const CThing::GetPlayer 0x004C7A30. The self stays the shared stand-in
//   ?Dest_val@@YIXPAX@Z (not this row's naming item).
#include "engine/CThing.h"
#include "engine/CPlayer.h"
void __fastcall Dest_val(void* self){ ((const CThing*)(void*)(((CBaseIntelligentPointer*)(reinterpret_cast<char*>(self)+8))->GetPItem()))->PeekPlayer(); }
// NUISystem::CUIDef::GetSizeofClass() -- the def's size: returns sizeof(CUIDef) = 0x228
// Leaf: ?GetSizeofClass@CUIDef@NUISystem@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006314B0, 6 bytes (`mov eax,228h ; ret`), virtual thiscall.
// Name (agent DEF13, 2026-12-06, PRIORITY def13): Ego_r.pdb + FableWin.pdb ?GetSizeofClass@CUIDef@NUISystem@@UAEKXZ; retail
//   ??_7CUIDef@NUISystem@@6B@ slot 20 = 0x006314B0 (the def11_pdcbE slot reader). Was the global stand-in ?GetSizeofClass@CUIDef@@QAEHXZ
//   (no namespace, non-virtual, int) over a one-line struct.
// Layout: engine/NUISystem_CUIDef.h (FABLE_RETAIL_CUIDEF: the typed retail members; sizeof 0x228 asserted), the define set of the landed
//   NUISystem::CUIDef::Copy 0x00631710 without its assignment opt-ins.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"
#include "engine/NUISystem_CUIDef.h"
namespace NUISystem {
unsigned long CUIDef::GetSizeofClass() { return sizeof(CUIDef); }
}

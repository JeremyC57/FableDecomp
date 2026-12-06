// CAIStateGroup_LightWorkCandle::ShouldBeLit() const -- a work candle is lit while it is not day
// Leaf: ?ShouldBeLit@CAIStateGroup_LightWorkCandle@@MBE_NXZ
// NF122 (2026-11-20, q4490): the callee 0x006BB2C0 is Ego_r.pdb / FableWin.pdb ?IsDay@CGameTimeManager@@QBE_NXZ on the +0x1C member
//   (CWorld::PGameTimeManager), declared by engine/CGameTimeManager.h (FABLE_RETAIL_CGAMETIMEMANAGER + _ISDAY); was the stand-in
//   M::Check_006bb2c0() reached through a cast of a void* member.
// Retail: Fable.exe @ 0x00946630, 19 bytes: call CAIStateGroupBase::PeekWorld 0x008FCFA0 ; mov ecx,[eax+1Ch] ; call CGameTimeManager::IsDay 0x006BB2C0 ;
//   neg al ; sbb eax,eax ; inc eax ; ret.
// Respell + port (agent BEH12, 2026-12-06; R522-7 port): Ego_r.pdb + FableWin.pdb ?ShouldBeLit@CAIStateGroup_LightWorkCandle@@MBE_NXZ (protected const
//   virtual; retail vftable 0x0128BE04 slot 15, which engine/CAIStateGroup_LightWorkCandle.h's landed _VIRTUAL_MODEL already declares). Was the free
//   stand-in @CAIStateGroup_LightWorkCandle_ShouldBeLit@0 reading a row-local struct S through the made-up GetS_946630; now the member, through
//   CAIStateGroupBase::PeekWorld (engine/CAIStateGroupBase.h _PEEK + _PEEK_PROTECTED: Ego_r + FableWin ?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ,
//   0x008FCFA0's own landed self) and CWorld::PeekGameTimeManager (engine/CWorld.h, FableWin.pdb, inline in retail; CWorld +0x1C PGameTimeManager).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_ISDAY
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTWORKCANDLE_VIRTUAL_MODEL
#include "engine/CGameTimeManager.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_LightWorkCandle.h"

bool CAIStateGroup_LightWorkCandle::ShouldBeLit() const
{
    return !PeekWorld().PeekGameTimeManager().IsDay();
}

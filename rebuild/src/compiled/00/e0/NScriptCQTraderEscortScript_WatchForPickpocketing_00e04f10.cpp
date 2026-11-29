// CQ_TraderEscortScript::WatchForPickpocketing(CScriptThing trader) -- watch thread: frame by frame, when the hero picks a pocket and the victim is this trader, count it (more than two marks the master data's pickpocketed-all-traders state as 2); when the trader is killed, reset that state to 0
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: WatchForPickpocketing
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E04F10, 531 bytes (544 with int3 padding), `ret 0Ch` (the 12-byte CScriptThing
//   is passed by value and destroyed here).
// Callees: CBaseClass::CBaseClass 0x0099A2D0 / ~CBaseClass 0x0099A2E0, ~CScriptThing 0x004AA840 (out of line on the
//   count path), CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, operator delete 0x00BFE9BC; the thing implementation's slots 18 MsgIsKilledBy (+0x48)
//   and 78 IsEqualTo (+0x138) through the inline CScriptThing wrappers; through the quest's interface (+0x40):
//   NewScriptFrame (slot 7), MsgOnHeroPickedPocket (slot 53, +0xd4).
// Layout (retail = Ego_r PDB -0x14): TraderPickpocketedCount +0x68; master data (+0x44) CQ_SunnyvaleMasterData::
//   DarkwoodPickpocketedAllTraders +0x120 (PDB offset).
// Shape: the landed CheckVictimHit 0x00DE81B0 by-value CScriptThing model plus a default-constructed local; for(;;)
//   with the terminating return first; ~CScriptThing __forceinline, with the count block between
//   `#pragma inline_depth(0)` / `#pragma inline_depth()` so its three returns call 0x004AA840 out of line; the inline
//   MsgIsKilledBy tests the null arm first (`if (!PImp.Data) return false;`) to get retail's `jne ; xor bl,bl ; jmp`.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (struct->class; already NScript). Same bytes.
#include "fable_compiler.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc); HP9 port of the
// local model (RHP8-5). Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() {}
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }
inline bool CScriptThing::operator==(const CScriptThing& other) const { return PImp->IsEqualTo(*other.PImp.Data); }

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

namespace NScript {
class CQ_SunnyvaleMasterData { public:
    unsigned char _pad000[0x120];
    long          DarkwoodPickpocketedAllTraders;       // +0x120
};

}   // namespace NScript (CScriptBase is global in retail)
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {

class CQ_TraderEscortScript : public CScriptBase {
public:
    CGameScriptInterface*   GSI;                        // +0x40
    CQ_SunnyvaleMasterData* PMasterData;                // +0x44
    unsigned char           _pad48[0x20];               // CommentTimer +0x48 .. ShownEarthTroll +0x71 start below
    long                    TraderPickpocketedCount;    // +0x68
    void WatchForPickpocketing(CScriptThing trader);
};

void CQ_TraderEscortScript::WatchForPickpocketing(CScriptThing trader)
{
    CScriptThing victim;
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        if (GSI->MsgOnHeroPickedPocket(victim)) {
            if (IsActiveThreadTerminating())
                return;
            if (victim == trader) {
#pragma inline_depth(0)
                if (IsActiveThreadTerminating())
                    return;
                ++TraderPickpocketedCount;
                if (IsActiveThreadTerminating())
                    return;
                if (TraderPickpocketedCount > 2) {
                    if (IsActiveThreadTerminating())
                        return;
                    PMasterData->DarkwoodPickpocketedAllTraders = 2;
                }
                return;
#pragma inline_depth()
            }
        }
        if (trader.MsgIsKilledBy("")) {
            if (IsActiveThreadTerminating())
                return;
            PMasterData->DarkwoodPickpocketedAllTraders = 0;
            return;
        }
        GSI->NewScriptFrame();
    }
}
}
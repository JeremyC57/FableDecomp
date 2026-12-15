// CTCEnemy::OnInitialActivate @ 0076c830
// Leaf: ?OnInitialActivate@CTCEnemy@@UAEXXZ
// Name fix (PLAN3 S2_SPLIT26S extension, N2 round 9): the self is Ego_r.pdb / FableWin.pdb ?OnInitialActivate@CTCEnemy@@UAEXXZ (release
//   tc_enemy.obj, 24 bytes in Ego_r), the CTCBase slot-6 override (??_7CTCEnemy@@6B@ 0x0126A47C slot 6 = 0x0076C830, rtti-vtables-full.tsv),
//   declared by the shared engine/CTCEnemy.h; was the free __fastcall stand-in ?CTCEnemy_OnInitialActivate@@YIXPAVCTCEnemy@@@Z. Its tail
//   call is the base CTCBase::OnInitialActivate 0x00686870 under its PDB name ?OnInitialActivate@CTCBase@@UAEXXZ (was the free stand-in
//   ?CTCEnemy_base_OnInitialActivate@@YIXPAVCTCEnemy@@@Z). Same call shape: the __fastcall `this` in ecx is the thiscall `this`, no
//   stack arguments, `jmp` to the base.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CTCEnemy.h"

// the player GUI at 0x013B8790; CPlayerGui::UpdateMiniMapMarkers(bool) 0x004378C0 (Ego_r.pdb / FableWin.pdb, chunk 563)
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    void UpdateMiniMapMarkers(bool force);   // 0x004378C0
};

void CTCEnemy::OnInitialActivate()
{
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().UpdateMiniMapMarkers(false);
    CTCBase::OnInitialActivate();
}

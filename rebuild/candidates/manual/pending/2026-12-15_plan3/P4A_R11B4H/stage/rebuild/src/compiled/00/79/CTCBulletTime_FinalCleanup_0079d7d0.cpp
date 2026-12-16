// CTCBulletTime::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCBulletTime@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079D7D0, thiscall, tail jump to FinalCleanup 0x0079D2D0 (no ret).
// Identity (P4A_R11B4H; rulings R11b, R11d item e, F1-H2): CTCBulletTime vftable 0x0126C49C slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCBulletTime; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCBulletTime_FinalCleanup -> ForwardTarget_0079d2d0 (the file keeps its name, ruling NAME-R1).
// Header: engine/CTCBulletTime.h, the guarded override FABLE_RETAIL_CTCBULLETTIME_ONREMOVE (declaration only; the sibling OnKill row CTCBulletTime_OnKill_0079d7c0.cpp makes the same tail call).
#define FABLE_RETAIL_CTCBULLETTIME_ONREMOVE
#define FABLE_RETAIL_CTCBULLETTIME_VSLOTS2
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CTCBULLETTIME
#define FABLE_RETAIL_CTCBULLETTIME_MEMBERS
#include "fable_compiler.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CParticleEmitter.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBulletTime.h"
void CTCBulletTime::OnRemove()
{
    FinalCleanup();
}

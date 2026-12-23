// NScript::CV_ArcheryCompetitionScript::CAC_Owner::OnPredicateFail() -- the owner was killed while Knothole Glade is loaded: tell the script
// Leaf: ?OnPredicateFail@CAC_Owner@CV_ArcheryCompetitionScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_ArcheryCompetitionScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E33660, length 154 bytes.
// Callees: 0x0099EBF0 CCharString(const char*, long) (x2), CGameScriptInterface (at +4) slot 12 (+0x30)
// IsRegionLoaded(const CCharString&), the owned CScriptThing's (+8) virtual slot 18 (+0x48, bool from a
// CCharString), 0x0099EAE0 ~CCharString (x2, each under its own construction flag).
// Shape: one `&&` condition with a CCharString temporary on each side: without C++ exceptions VC7.1 tracks the
// constructed temporaries in a flag register (ebx = 1, then 3) and destroys them after the condition's value
// has been parked in a frame byte; the flag store happens only when that byte is set. Both strings are IMPLICIT
// conversions of the literals (`IsRegionLoaded("KnotholeGlade")`): the temporary is built before the object
// pointer is fetched and re-addressed with `lea` for the call; an explicit `CCharString("...")` loads the
// object first and pushes the constructor's returned pointer. The zero store ahead of the first constructor
// is the flag word's frame home.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_ArcheryCompetitionScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_ArcheryCompetitionScript::CAC_Owner::OnPredicateFail()
{
    if (Game->IsRegionLoaded("KnotholeGlade") && Me.MsgIsKilledBy(""))
        ParentClass.IsOwnerDead = true;
}

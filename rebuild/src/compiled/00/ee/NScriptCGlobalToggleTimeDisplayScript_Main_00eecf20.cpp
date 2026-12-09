// NScript::CGlobal_ToggleTimeDisplayScript::Main() -- toggle the time display and deactivate the active quest (this toggle script) at once
// Leaf: ?Main@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EECF20, 69 bytes, thiscall, plain `ret`.
// Identity (proven): slot 2 (Main) of the level-script vtable 0x012F57A0 (slot 1 = `NScript::CGlobal_ToggleTimeDisplayScript::RegisterMain`), stored by 0x00EECEF0; ?Main@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXXZ is in Ego_r.pdb and FableWin.pdb.
// Label: the manifest's "sub_00eecf20" is a gap-scan placeholder.
// Callees: interface slots 340 DisplayTime(bool), 655 GetActiveQuestName() (CCharString by value), 281 DeactivateQuestLater(const CCharString&, unsigned long); ~CCharString 0x0099EAE0.
// Layout: retail CScriptBase is 0x40 bytes (Ego_r.pdb 0x54), then the interface +0x40 (and the master data +0x44 where the ctor takes one); the script's own members sit 0x14 below their Ego_r.pdb offsets: no master data (the ctor takes only the interface), TimeDisplayActive +0x44 (Ego_r.pdb +0x58).
// Shape: the DeactivateQuestLater vtable (edi) is read once, before the GetActiveQuestName argument call.
// Port (agent BEH70, run scripts; PRIORITY beh69 headers): the row-local NScript::CGlobal_ToggleTimeDisplayScript -> the new shared
//   engine/CGlobal_ToggleTimeDisplayScript.h (base CLevelScriptNoMasterBase in Ego_r.pdb and FableWin.pdb; Game +0x40, TimeDisplayActive +0x44,
//   sizeof 0x48). Same bytes.
class CCharString {                                      // 4 bytes: the counted string-data pointer
public:
    void* PStringData;
    CCharString();                                        // 0x0099E4B0
    CCharString(const char* text, long length = -1);      // 0x0099EBF0
    CCharString(const CCharString& other);                // 0x0099EC30
    ~CCharString();                                       // 0x0099EAE0
};
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// CGameScriptInterfaceBase is the retail abstract script interface from the shared headers (FABLE_RETAIL_NSCRIPT
//   opt-in: CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x0126009C, 917 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterfaceBase.h"
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CGlobal_ToggleTimeDisplayScript.h"

void NScript::CGlobal_ToggleTimeDisplayScript::Main()
{
    TimeDisplayActive = !TimeDisplayActive;
    Game->DisplayTime(TimeDisplayActive);
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}
// NScript::CGuildSealTriggerTestScript::Main() -- bind the "GuildSealTrigger" entity script (CGuildSealTriggerTestScript::CGuildSealTrigger::Alloc), finish adding the scripted entities here and in the game interface
// Leaf: ?Main@CGuildSealTriggerTestScript@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EFBCA0, 137 bytes, thiscall, plain `ret`.
// Identity (probable): slot 2 (Main) of the script vtable 0x012F6BD4 (stored by the landed CGuildSealTriggerTestScript constructor); no PDB entry (test script); the
//   binding's allocator 0x00EFBD40 is the landed CGuildSealTriggerTestScript::CGuildSealTrigger::Alloc and its name literal 0x012F6C0C is "GuildSealTrigger".
// Callees: scalar operator new 0x00BFEA1A (0x1C = sizeof(CEntityScriptBinding<CGuildSealTriggerTestScript>)), CCharString(const char*, long)
//   0x0099EBF0 / CCharString(const CCharString&) 0x0099EC30 / ~CCharString 0x0099EAE0, CScriptBase::AddEntityScriptBinding
//   0x00CB8230, CScriptBase::PostAddScriptedEntities 0x00CB8930, CGameScriptInterface::PostAddScriptedEntities (slot 64,
//   +0x100); the binding vtable 0x012F6C04.
// Shape (family K071, representative 0x00E96F10): the landed CQ_GuildTrainingWoodsDepartureScript::Main 0x00D61D20 binding
//   idiom with flags 0: the conditional name temporary of the new-expression is tracked in ebx and destroyed after the call.
class CCharString {
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
};
void* __cdecl operator new(unsigned int size);          // 0x00BFEA1A
class CScriptThing;
class CScriptDataBase;
class CEntityScriptBase;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
// CEntityScriptBinding<T>: the shared retail template. Class table 0x012F6C04: GetEntityScriptName 0x00EFBD30, CreateActiveEntityScript 0x00EFBF80; the names stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#include "engine/CEntityScriptBinding.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
class CPersistContext;
// CScriptBase / CLevelScriptBase<T>: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40; CLevelScriptBase<T> Game +0x40, MasterScriptData +0x44).
#include "engine/CLevelScriptBase.h"
namespace NScript { class CDanyalTestScriptsData; }
namespace NScript {
class CGuildSealTriggerTestScript : public CLevelScriptBase<NScript::CDanyalTestScriptsData> {
public:
    class CGuildSealTrigger { public: static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CGuildSealTriggerTestScript& parent, CScriptDataBase* data, const CScriptThing& me); };   // 0x00EFBD40
    virtual void Main();
};
void CGuildSealTriggerTestScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CGuildSealTriggerTestScript>("GuildSealTrigger", this, &CGuildSealTrigger::Alloc, 0));
    PostAddScriptedEntities();
    Game->PostAddScriptedEntities();
}
}
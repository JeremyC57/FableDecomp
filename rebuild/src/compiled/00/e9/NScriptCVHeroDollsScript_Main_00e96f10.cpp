// NScript::CV_HeroDollsScript::Main() -- bind the "BS_Teacher" entity script (CV_HeroDollsScript::CBS_Teacher::Alloc), finish adding the scripted entities here and in the game interface
// Leaf: ?Main@CV_HeroDollsScript@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E96F10, 137 bytes, thiscall, plain `ret`.
// Identity (proven): slot 2 (Main) of the script vtable 0x012ECE7C (stored by the landed CV_HeroDollsScript constructor); FableWin.pdb / Ego_r.pdb ?Main@CV_HeroDollsScript@NScript@@UAEXXZ; the
//   binding's allocator 0x00E96FB0 is the landed CV_HeroDollsScript::CBS_Teacher::Alloc and its name literal 0x012E5F34 is "BS_Teacher".
// Callees: scalar operator new 0x00BFEA1A (0x1C = sizeof(CEntityScriptBinding<CV_HeroDollsScript>)), CCharString(const char*, long)
//   0x0099EBF0 / CCharString(const CCharString&) 0x0099EC30 / ~CCharString 0x0099EAE0, CScriptBase::AddEntityScriptBinding
//   0x00CB8230, CScriptBase::PostAddScriptedEntities 0x00CB8930, CGameScriptInterface::PostAddScriptedEntities (slot 64,
//   +0x100); the binding vtable 0x012ECEAC.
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
// CEntityScriptBinding<T>: the shared retail template. Class table 0x012ECEAC: GetEntityScriptName 0x00E96FA0, CreateActiveEntityScript 0x00E98460; the names stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#include "engine/CEntityScriptBinding.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
class CPersistContext;
// CScriptBase / CLevelScriptBase<T>: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40; CLevelScriptBase<T> Game +0x40, MasterScriptData +0x44).
#include "engine/CLevelScriptBase.h"
namespace NScript { class CQ_SunnyvaleMasterData; }
namespace NScript {
class CV_HeroDollsScript : public CLevelScriptBase<NScript::CQ_SunnyvaleMasterData> {
public:
    class CBS_Teacher { public: static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_HeroDollsScript& parent, CScriptDataBase* data, const CScriptThing& me); };   // 0x00E96FB0
    virtual void Main();
};
void CV_HeroDollsScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CV_HeroDollsScript>("BS_Teacher", this, &CBS_Teacher::Alloc, 0));
    PostAddScriptedEntities();
    Game->PostAddScriptedEntities();
}
}
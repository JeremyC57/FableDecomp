// CEntityScriptBinding<NScript::CQ_BanditCampBossBattleScript>::GetEntityScriptName() const -- the registered entity-script name (EntityScriptName, +0x04)
// Leaf: ?GetEntityScriptName@?$CEntityScriptBinding@VCQ_BanditCampBossBattleScript@NScript@@@@UBEABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D04760, 4 bytes: lea eax,[ecx+4]; ret.
// Identity: slot 0 of the CEntityScriptBinding<CQ_BanditCampBossBattleScript> vtable 0x012C8A6C (slot 1 CreateActiveEntityScript 0x00D0EC50, landed; the vtable is stored by
// the binding registrations in the script's code near 0x00D038E0); FableWin.pdb ?GetEntityScriptName@?$CEntityScriptBinding@VCQ_BanditCampBossBattleScript@NScript@@@@UBEABVCCharString@@XZ.
// Shape: engine/CEntityScriptBinding.h defines the member inline (slot 0 of every binding vtable); this TU instantiates only it (the family-gesn rows' form).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBinding.h"
namespace NScript { class CQ_BanditCampBossBattleScript; }   // the level script; only T* enters the binding's layout
template const CCharString& CEntityScriptBinding<NScript::CQ_BanditCampBossBattleScript>::GetEntityScriptName() const;

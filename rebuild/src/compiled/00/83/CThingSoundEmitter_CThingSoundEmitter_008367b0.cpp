// CThingSoundEmitter::CThingSoundEmitter() -- CThing(type 6) base, the sound emitter / attach flags cleared, the attached-thing intelligent pointer;
//   kill-on-level-unload cleared when the editor is not active
// Leaf: ??0CThingSoundEmitter@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008367B0, 89 bytes, thiscall. Stores ??_7CThingSoundEmitter@@6B@ 0x01272C24 (46 slots) and the
//   CIntelligentPointer<const CThing> vftable 0x01237F1C after the out-of-line CBaseIntelligentPointer ctor 0x00A01B10; then
//   CMainGameComponent slot 9 IsEditorActive (+0x24) and CThing::SetToKillOnLevelUnload(false) 0x004C9C40.
// Port (agent BEH24, 2026-12-06, the 0x004C9030 unit): the local CThing / CMainGameComponent / CThingSoundEmitter models replaced by the shared
//   headers. The base ctor binds ??0CThing@@IAE@K@Z (protected, Ego_r + FableWin) through FABLE_RETAIL_CTHING_CLASSTYPE_CTOR (was the public QAE
//   alias of the local model). The ctor is user-declared public in Ego_r + FableWin (FABLE_RETAIL_CTHINGSOUNDEMITTER_CTOR, R1). This TU emits
//   ??_7CThingSoundEmitter with retail's slots through FABLE_RETAIL_CTHING_ORIGINAL_VTABLE + the class's overrides (slot 8 OnCreate and the
//   destructor in _SOUNDEMITTER; slots 19 / 21 / 27 in the new _OVERRIDES) and its ??_GCThingSoundEmitter (retail 0x00836C10: the call form,
//   ~CThingSoundEmitter 0x00836A50 then CThing::operator delete 0x004C73B0, both out of this TU's reach). The slot-9 engine query is
//   CMainGameComponent::IsEditorActive (vtable 0x0122F180 slot 9, Ego_r ?IsEditorActive@CMainGameComponent@@UBE_NXZ; was the made-up
//   IsLevelPersistent of the local model).
// Shape: init-list members in declaration order around the intelligent pointer (the member address kept in edi); the engine query is a body `if`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_CTOR
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_MEMBERS
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_OVERRIDES
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingSoundEmitter.h"

CThingSoundEmitter::CThingSoundEmitter()
    : CThing(6), PSoundEmitter(0), AttachedToThing(false), ContinuePlayingAfterAttachedThingDeath(false)
{
    if (!CMainGameComponent::Get()->IsEditorActive())
        SetToKillOnLevelUnload(false);
}

// NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::CEndGameBarrier(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity script: entity-script base over the parent's interface and Me, the parent pointer, two empty script things (ForceField1, ForceField2), the master data last
// Leaf: ??0CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00cdfeb0, length 102 bytes (ret 0Ch; vtable 0x012C3434). Catalog label
// "CTCLightningOrb::CTCLightningOrb" is propagated: the vtable store is an entity script's (base CEntityScriptBase 0x012C3224, no RTTI
// locator), and it sits right before CEndGameBarrier::OnPredicateFail @ 0x00CDFF50; its only caller is the 0x34-byte factory @ 0x00CDFE30.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, CBaseClass::CBaseClass @ 0x0099A2D0 (x2, inline
// CScriptThing() ctors storing vtable 0x01238C8C and zeroing PImp).
// Layout = Ego_r.pdb CEndGameBarrier (52 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18,
// ForceField1 +0x1C, ForceField2 +0x28.
// Shape: the landed CDarkwoodTrader constructor (0x00E01670): Game is a plain initialiser stored before the base vtable, the
// Me copy follows, the derived vtable precedes ParentClass, the two default CScriptThings, PMasterData a body assignment stored last.
// Naming wave 35: identity reg 00cde8cf "EndGameBarrier" in 00cde420; Alloc 00cdfe30; vtable 012c3434; called by the Alloc after operator new; PDB ??0CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@; refs(call)=Alloc; was under-qualified CEndGameBarrier::CEndGameBarrier (wave3/labels_alloc.tsv); PDB ??0CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z in FableWin.pdb.
//   Was `??0CEndGameBarrier@@QAE@PAUCScriptOwner@@PAXABVCScriptThing@@@Z`: the parent stand-in CScriptOwner is the PDB outer NScript::CPersonalScript_GlobalThingsScript and the class is nested in it with the PDB
//   parameter types (the parent by reference, as the PDB spells it; same pointer ABI); same bytes.
// Port (link names, 00CE0EC0): the row-local owner, vector and entity models are gone; the entity is the one of engine/CPersonalScript_GlobalThingsScript.h
//   (opt-in FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_ALLOC_INCLASS, as in the landed Alloc of this class). The unit now emits the class table with
//   retail's slots and the deleting destructor 0x00CE0EC0, which is an include row of this one.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_ALLOC_INCLASS
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_OVERRIDES
#include "engine/CPersonalScript_GlobalThingsScript.h"
// Retail expands the default constructor for the two members (ForceField1, ForceField2); the destructor stays a call (0x004AA840) in 0x00CE0EC0.
inline CScriptThing::CScriptThing() { }
FABLE_STATIC_ASSERT(sizeof(NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier) == 0x34);

NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::CEndGameBarrier(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
// The destructor text (0x004AA840) stands behind the constructor, which calls the copy constructor: the ??_GCScriptThing of this unit is then the home's 0x004AB170.
inline CScriptThing::~CScriptThing() { }

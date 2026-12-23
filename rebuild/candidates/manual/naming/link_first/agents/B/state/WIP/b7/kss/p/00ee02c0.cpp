// NScript::CV_TravellingHeroesScript::CTH_SnowTroll::CTH_SnowTroll(CV_TravellingHeroesScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity script: entity-script base over the parent's interface and Me, the parent pointer, two empty script things (Entrance, Exit), the master data last
// Leaf: ??0CTH_SnowTroll@CV_TravellingHeroesScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ee02c0, length 102 bytes (ret 0Ch; vtable 0x012F42B0). Catalog label
// "CTCLightningOrb::CTCLightningOrb" is propagated: the vtable store is an entity script's (base CEntityScriptBase 0x012C3224, no RTTI
// locator), and it sits among the CTH_ (Travelling Heroes) scripts; the only PDB entity scripts of 52 bytes with CScriptThings at +0x1C/+0x28 are CEndGameBarrier and CTH_SnowTroll (0x00CDFEB0 is the former); only caller the factory @ 0x00EE0240.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, CBaseClass::CBaseClass @ 0x0099A2D0 (x2, inline
// CScriptThing() ctors storing vtable 0x01238C8C and zeroing PImp).
// Layout = Ego_r.pdb CTH_SnowTroll (52 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18,
// Entrance +0x1C, Exit +0x28.
// Shape: the landed CDarkwoodTrader constructor (0x00E01670): Game is a plain initialiser stored before the base vtable, the
// Me copy follows, the derived vtable precedes ParentClass, the two default CScriptThings, PMasterData a body assignment stored last.
// Naming wave 35: identity reg 00edef4d "TH_SnowTroll" in 00eded10; Alloc 00ee0240; vtable 012f42b0; called by the Alloc after operator new; PDB ??0CTH_SnowTroll@CV_TravellingHeroesScript@NScript@@; refs(call)=Alloc; Anniversary RTTI agrees (high); was under-qualified CTH_SnowTroll::CTH_SnowTroll (wave3/labels_alloc.tsv); PDB ??0CTH_SnowTroll@CV_TravellingHeroesScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z in FableWin.pdb.
//   Was `??0CTH_SnowTroll@@QAE@PAUCScriptOwner@@PAXABVCScriptThing@@@Z`: the parent stand-in CScriptOwner is the PDB outer NScript::CV_TravellingHeroesScript and the class is nested in it with the PDB
//   parameter types (the parent by reference, as the PDB spells it; same pointer ABI); same bytes.
// Port (link names, 00EE1BE0): the row-local owner, vector and entity models are gone; the entity is the one of engine/CV_TravellingHeroesScript.h
//   (opt-in FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_SNOWTROLL_CTOR, as in the landed Alloc of this class). The unit now emits the class table with
//   retail's slots and the deleting destructor 0x00EE1BE0, which is an include row of this one.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_SNOWTROLL_CTOR
#include "engine/CV_TravellingHeroesScript.h"
// Retail expands the default constructor for the two members (Entrance, Exit); the destructor stays a call (0x004AA840) in 0x00EE1BE0.
inline CScriptThing::CScriptThing() { }
FABLE_STATIC_ASSERT(sizeof(NScript::CV_TravellingHeroesScript::CTH_SnowTroll) == 0x34);

NScript::CV_TravellingHeroesScript::CTH_SnowTroll::CTH_SnowTroll(CV_TravellingHeroesScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
// The destructor text (0x004AA840) stands behind the constructor, which calls the copy constructor: the ??_GCScriptThing of this unit is then the home's 0x004AB170.
inline CScriptThing::~CScriptThing() { }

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
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_CTH_SNOWTROLL_CTOR
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_CTH_SNOWTROLL_VIRTUALS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_TravellingHeroesScript.h"
inline CScriptThing::CScriptThing() { }

NScript::CV_TravellingHeroesScript::CTH_SnowTroll::CTH_SnowTroll(CV_TravellingHeroesScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}

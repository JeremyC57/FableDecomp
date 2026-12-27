// NScript::CV_FishingCompetitionScript::CFishCompOrganiser::CFishCompOrganiser(CV_FishingCompetitionScript& parent, CScriptDataBase* masterData, const CScriptThing& me) -- the fishing-competition organiser's entity script: entity-script base over the quest's interface and Me, the hero and organiser handles, the empty cut-scene argument map, the competition-entry string and the two empty def-name vectors, the master data last
// Leaf: ??0CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: landed unnested as CFishCompOrganiser(CScriptOwner*, void*, const CScriptThing&); respelled on the PDB constructor of the
//   nested class (Ego_r / FableWin ??0CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z:
//   the owning CV_FishingCompetitionScript by reference, the master data a CScriptDataBase*) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E7EF70, 169 bytes, `ret 0Ch`. The catalog label "CGameScriptThing" is propagated:
//   the only caller is the factory 0x00E7EEF0 (`push 78h`, operator new, this ctor), registered at 0x00E7E516 under
//   "FishCompOrganiser"; vtable 0x012EA620 over the entity-script base vtable 0x012C3224.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, CBaseObject::CBaseObject (of the handles)
//   @ 0x0099A380 (x2, vtable 0x0127094C), malloc @ 0x00BFEA0E (the map's 0x18-byte header), CCharString::CCharString() @
//   0x0099E4B0.
// Layout (Ego_r.pdb CFishCompOrganiser, 0x84 bytes; retail 0x78: the map and the two vectors are 12 bytes, PDB 16):
//   CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18, seh_Hero +0x1c, seh_Organiser +0x2c,
//   csargs +0x3c, CommentHitByHero / Conversation / FishingRodsInGame / FishTypesInGame / FishingPrizes +0x48..+0x58
//   (not initialised), CompetitionEntry +0x5c, RodDef +0x60, FishDef +0x6c.
// Shape: the landed entity-script ctor model (CBriarRose 0x00D9E930): Game (= parent->+0x40) is a plain initialiser
//   stored before the base vtable, ParentClass before this class's vtable, member objects after it (zero words share
//   ebx), the STLport map header cleared/allocated/self-linked, PMasterData a body assignment stored last.
// Model: engine/NScript_CV_FishingCompetitionScript.h (its switch _CFISHCOMPORGANISER_ALLOC_INCLASS declares the class and this constructor); every class is the shared one.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
#include "engine/NScript_CV_FishingCompetitionScript.h"
NScript::CV_FishingCompetitionScript::CFishCompOrganiser::CFishCompOrganiser(CV_FishingCompetitionScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}

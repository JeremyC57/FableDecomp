// NScript::CV_FishingCompetitionScript::CFishCompOrganiser::~CFishCompOrganiser() -- implicit entity-script destructor: destroy the FishDef / RodDef vector<CCharString>, CompetitionEntry, clear and free the csargs map, destroy seh_Organiser and seh_Hero, then ~CEntityScriptBase
// Leaf: ??1CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E7F210, 281 bytes, thiscall, tail jump to ~CEntityScriptBase 0x00F35B40; sole caller the
//   scalar deleting dtor 0x00E7F1F0 (slot 0 of the RTTI-less entity vtable 0x012EA620).
// Identity (proven): vtable 0x012EA620 is stored only by the ctor 0x00E7EF70, whose only caller is the factory 0x00E7EEF0
//   (`push 78h ; call new ; ... call 0x00E7EF70`); CV_FishingCompetitionScript::Main 0x00E7E370 (slot 2 of the quest vtable,
//   0x012EA480 holds it) stores that factory at 0x00E7E513 in the CEntityScriptBinding record (vtable 0x012EA57C) named
//   "FishCompOrganiser" (string 0x012EA554; the record before it, factory 0x00E7EC90, is "FishCompCompetitor" 0x012EA568);
//   the quest is V_FishingCompetition (S_VFC, Alloc 0x00E81EB0 in refs/script_recovery/conversion_queue.tsv). Ego_r.pdb
//   carries ??1CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@UAE@XZ, the ctor
//   ??0CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z and an Ego_r
//   size 0x84 = 0x78 + 4 (Dinkumware map) + 2 x 4 (Dinkumware vectors). The catalog label
//   CParticleEmitter::~CParticleEmitter_ScreenFree is a placeholder. No vtable store in the body = compiler-generated dtor.
//   (The manifest ctor label "CGameScriptThing" on 0x00E7EF70 is propagated too.)
// Layout: Ego_r.pdb CV_FishingCompetitionScript::CFishCompOrganiser (CEntityScriptBase 0x14 as in retail; - 4 after the map,
//   - 4 more after RodDef): ParentClass +0x14, PMasterData +0x18, seh_Hero +0x1c, seh_Organiser +0x2c, csargs +0x3c,
//   CommentHitByHero +0x48, Conversation +0x4c, FishingRodsInGame +0x50, FishTypesInGame +0x54, FishingPrizes +0x58,
//   CompetitionEntry +0x5c, RodDef +0x60, FishDef +0x6c (0x78 = the factory's `new` size).
// Callees: STLport ~vector<CCharString> inline (~CCharString 0x0099EAE0 per element, free 0x00BFEA14), ~CCharString, the
//   map<CCharString,CCharString> clear inline with the out-of-line _Rb_tree::_M_erase 0x009AA830 and the header node free
//   (STLport text as the landed 0x00E68EB0), the seh_* implicit dtors inline (PImp release, operator delete 0x00BFE9BC,
//   vtable 0x0126008C, ~CBaseObject 0x0099A430), ~CEntityScriptBase 0x00F35B40.
// TU: the PDB ctor is defined (retail keeps it out of line at 0x00E7EF70), which emits the vtable, ??_G and this implicit dtor.
// Shape: the compiler writes the implicit destructor in the file with the constructor: the landed row 0x00E7EF70, included below with no code
//   of its own (Option S: one retail compiland).
#include "../src/compiled/00/e7/NScriptCVFishingCompetitionScriptCFishCompOrganiser_CFishCompOrganiser_00e7ef70.cpp"

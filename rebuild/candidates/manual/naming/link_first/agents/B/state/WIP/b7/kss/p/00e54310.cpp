// CV_BookCollectingScript::CV_BookCollectingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base, interface/data pair, vtable 0x012E5EFC, empty BookReactions vector, the Boy/Girl entity handles and three empty book vectors
// Leaf: ??0CV_BookCollectingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E54310, length 147 bytes (padded to 160), `ret 8`.
// Catalog label "CV_BanditCampPathScript" is wrong: the factory 0x00E57A50 (`push 0B8h`, this ctor) is registered
// at 0x00CD849C under "S_VBC" / "V_BookCollecting", and the PDB CV_BookCollectingScript layout fits the stores.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x0099A380 (x2).
// Layout (retail; PDB -0x14 up to the first vector, retail STLport vectors are 12 bytes): BookReactions +0x4c,
// seh_Boy +0x58, seh_Girl +0x68 (CScriptGameResourceObjectScriptedThingBase, vtable 0x0127094C), bools/longs
// +0x78..+0x93 (not initialised), BookDef +0x94, BookDonated +0xa0, BookOwned +0xac (retail size 0xB8).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
// TU: the constructor stands in the unit of its destructor 0x00E57AA0, which holds the shared class engine/CV_BookCollectingScript.h; included below with no code
//   of its own (Option S). With the local class that stood here the unit emitted another scalar deleting destructor (48 bytes) than 0x00E57A80 (30).
// Pick-any: ??_GCCharString@@QAEPAXI@Z, 30 bytes, is the copy of 0x00E57AA0 (same text; the homes 0x004509F8 and 0x00CD22A4 have 28). Nothing in this object refers to it.
#include "../src/compiled/00/e5/NScriptCVBookCollectingScript_CVBookCollectingScript_00e57aa0.cpp"

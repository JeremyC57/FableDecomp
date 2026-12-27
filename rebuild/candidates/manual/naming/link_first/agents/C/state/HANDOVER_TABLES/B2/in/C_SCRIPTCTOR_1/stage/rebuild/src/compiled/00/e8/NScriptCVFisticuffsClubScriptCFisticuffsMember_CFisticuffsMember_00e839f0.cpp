// NScript::CV_FisticuffsClubScript::CFisticuffsMember::~CFisticuffsMember() -- implicit entity-script destructor: destroy BooName and CheerName, deregister ShoutTimer, then ~CEntityScriptBase
// Leaf: ??1CFisticuffsMember@CV_FisticuffsClubScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E839F0, 45 bytes, thiscall, tail jump to ~CEntityScriptBase 0x00F35B40; sole caller
//   the scalar deleting dtor 0x00E839D0 (slot 0 of the RTTI-less entity vtable 0x012EB0F8).
// Identity (proven): vtable 0x012EB0F8 is stored only by the landed ctor 0x00E83920 (??0CFisticuffsMember@CV_FisticuffsClubScript@
//   NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z), whose only caller is the factory 0x00E838A0 (`push 30h` = sizeof
//   Ego_r CFisticuffsMember, 48), bound as "FisticuffsMember" at 0x00E822D4; its slots are the landed OnPredicateFail 0x00E83990 /
//   Init 0x00E83A20 and GetParentScript 0x00E83980 (`mov eax,[ecx+14h]` = ParentClass). FableWin.pdb carries
//   ??1CFisticuffsMember@CV_FisticuffsClubScript@NScript@@UAE@XZ (0x03A0A280, after ??_G 0x03A0A0C0); no vtable store in the body =
//   compiler-generated dtor. The catalog label CQ_MinionCampScript::StartMinionSpawnTimer is propagated, and the landed ??_G
//   0x00E839D0 calls this row through the stand-in `CLandscapeBackgroundPatch_dtor_00e839f0` (NAME_FIXES.tsv).
// Layout: Ego_r.pdb CV_FisticuffsClubScript::CFisticuffsMember (0x30, entity scripts keep their PDB offsets; the landed ctor
//   writes the same): CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18, PerformingCheerOrBoo +0x1c, FC_Status +0x20,
//   ShoutTimer +0x24, CheerName +0x28, BooName +0x2c.
// Callees: CCharString::~CCharString 0x0099EAE0 (x2), CTimer::~CTimer inline (engine/CTimer.h: interface slot 88 DeregisterTimer,
//   +0x160, through pDSTGame 0x0143E8F8), ~CEntityScriptBase 0x00F35B40 (tail).
// TU: the compiler writes this function in the file of 0x00E83920, which is included with no code of its own.
#include "../src/compiled/00/e8/NScriptCVFisticuffsClubScriptCFisticuffsMember_CFisticuffsMember_00e83920.cpp"

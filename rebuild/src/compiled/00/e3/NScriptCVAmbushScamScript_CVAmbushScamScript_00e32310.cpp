// NScript::CV_AmbushScamScript::~CV_AmbushScamScript() -- implicit village-script destructor: the five RandomSpeech strings (count-down loop), the RandomSpeechTimer deregistration, then ~CScriptBase
// Leaf: ??1CV_AmbushScamScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E32310, 57 bytes (+ int3 padding), thiscall; tail `jmp ~CScriptBase` 0x00CBD510.
// Identity (proven, two sources): the only caller 0x00E322F3 is the scalar deleting destructor 0x00E322F0, slot 0 of the RTTI-less vtable
//   0x012E2428; that vtable is stored only by the ctor 0x00E2AB60, whose only caller is the Alloc 0x00E322C0 (`push 0x94` ; operator
//   new ; ctor), stored by the script-registration routine next to the save tag "S_VAS" (0x012F778C); refs/script_recovery/
//   conversion_queue.tsv lists that tag and allocator as the village script V_AmbushScam, i.e. NScript::CV_AmbushScamScript (FableWin.pdb
//   ??0CV_AmbushScamScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z and ??1CV_AmbushScamScript@NScript@@UAE@XZ). The body stores
//   no vtable of its own: the compiler-generated destructor. The catalog label is propagated and wrong (NAME_FIXES.tsv).
// Callees: ??1CCharString@@QAE@XZ 0x0099EAE0 (RandomSpeech[5], an inline count-down loop), the inline ~CTimer (engine/CTimer.h:
//   pDSTGame 0x0143E8F8 slot 88 DeregisterTimer(TimerIndex) at +0x160), ??1CScriptBase@@UAE@XZ 0x00CBD510 (tail).
// Layout: Ego_r.pdb members at Ego_r offset - 0x14 (retail CScriptBase 0x40 vs Ego_r 0x54; CLevelScriptBase<T> Game +0x40 /
//   MasterScriptData +0x44) (members from QuestFinished +0x48 to RandomSpeechTimer +0x7C (CTimer) and RandomSpeech[5] +0x80; sizeof 0x94 = the Alloc's
//   `push 94h`). CLevelScriptBase<T> comes from engine/CLevelScriptBase.h with the retail opt-in
//   FABLE_RETAIL_CLEVELSCRIPTBASE (hdr/ overlay, chunk 713): retail's ~CLevelScriptBase<T> is compiler-generated, so the implicit
//   derived dtor tail-jumps ~CScriptBase; with the header's default out-of-line declaration it would jump to ??1?$CLevelScriptBase.
//   T = NScript::CQ_SunnyvaleMasterData as in the landed village-script rows (0x00E376D0, 0x00ED7640); T changes no byte or symbol
//   here and is not separately proven for this script.
// TU: one file with the constructor 0x00E2AB60: the implicit destructor comes with the class table (thin row).
#include "../src/compiled/00/e2/NScriptCVAmbushScamScript_CV_AmbushScamScript_00e2ab60.cpp"

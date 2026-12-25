// CCreatureAction_SheatheTrophy::~CCreatureAction_SheatheTrophy() -- implicit destructor: release the inherited PFollowUpAction counted pointer (+0xa8), then ~CCreatureActionBase (tail jump)
// Leaf: ??1CCreatureAction_SheatheTrophy@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DF920, 75 bytes: push esi ; mov esi,ecx ; mov eax,[esi+0ACh] ; test ; je ; dec [eax] ;
//   reload ; cmp [eax],0 ; jne ; mov ecx,[eax+8] ; call [eax+4] ; reload ; push ; call operator delete ; add esp,4 ;
//   mov [esi+0A8h],0 ; mov [esi+0ACh],0 ; mov ecx,esi ; pop esi ; jmp 0x00693EF0. No caller (unreferenced COMDAT).
// Identity (proven): it sits in the CTCTrophy TU between CCreatureAction_SheatheTrophy's constructor 0x006DF900 (calls the
//   CCreatureAction_SheatheItemToInventory(CThingCreatureBase&, CCreatureActionBase*, long) ctor 0x0069FFD0 with (creature, 0,
//   0x3EA), stores vtable 0x0125FB14 = RTTI .?AVCCreatureAction_SheatheTrophy@@) and that class's scalar deleting destructor
//   0x006DF9B0 (slot 0 of 0x0125FB14), which inlines this exact member sequence before `call 0x00693EF0`. The TU destroys a
//   local CCreatureAction_SheatheTrophy by name in CCreatureAction_ShowToSheatheTrophy::FinishAction 0x006DD980 (inline ctor,
//   `mov [esp+8],0x0125FB14`, SetCurrentAction). FableWin.pdb names ??0CCreatureAction_SheatheTrophy@@QAE@AAVCThingCreatureBase@@@Z
//   and ??1CCreatureAction_SheatheTrophy@@UAE@XZ; Ego_r.pdb lists its Clone but no ??1 (compiler-generated: no vtable store).
//   RTTI SheatheTrophy : CCreatureAction_SheatheItemToInventory : CCreatureActionBase (rtti_bases.tsv). The manifest label
//   `_Dest_val<...CCountedPointer<C3DSkeletalMorphTarget>...>` is propagated.
// Callees: the count block's DeleteFunc (`mov ecx,[eax+8] ; call [eax+4]`), operator delete 0x00BFE9BC,
//   CCreatureActionBase::~CCreatureActionBase 0x00693EF0 (tail jump).
// Unit (account C, 2026-12-25): the file of ShowToSheatheTrophy::FinishAction 0x006DD980, whose object destroys a local action and emits the class table and with them this function (no code of its own).
#include "../src/compiled/00/6d/CCreatureActionShowToSheatheTrophy_FinishAction_006dd980.cpp"

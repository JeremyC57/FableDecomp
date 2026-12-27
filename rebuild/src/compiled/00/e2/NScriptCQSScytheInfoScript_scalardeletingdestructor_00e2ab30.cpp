// NScript::CQS_ScytheInfoScript::`scalar deleting destructor'(unsigned int flags) -- the implicit ~CQS_ScytheInfoScript expanded (the two STLport map members destroyed out of line, then ~CScriptBase), then free the object when bit 0 is set
// Leaf: ??_GCQS_ScytheInfoScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E2AB30, 48 bytes, thiscall, `ret 4`: push esi ; mov esi,ecx ; lea ecx,[esi+58h] ; call 0x00CDBFB0 ;
//   lea ecx,[esi+4Ch] ; call 0x009AC310 ; mov ecx,esi ; call 0x00CBD510 ; test [esp+8],1 ; je ; push esi ; call operator delete
//   0x00BFE9BC ; add esp,4 ; mov eax,esi ; pop esi.
// Identity (two sources): slot 0 of the script vtable 0x012E22C8, the vtable the landed constructor 0x00E299F0
//   (??0CQS_ScytheInfoScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z) stores, whose slots 1..3 are the landed
//   ?RegisterMain@CQS_ScytheInfoScript@NScript@@UAEXXZ 0x00E29A80, ?Main@... 0x00E29B20 and ?Init@... 0x00E29A70 (slot 4 is CScriptBase's
//   OnPersist 0x00CBD4E0); Ego_r.pdb ??_GCQS_ScytheInfoScript@NScript@@UAEPAXI@Z (0x00E77610, right after ??1 0x00E77500).
// Callees: std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>::~map 0x00CDBFB0 (cs_chars), std::map<CCharString,CCharString>
//   ::~map 0x009AC310 (cs_args), CScriptBase::~CScriptBase 0x00CBD510 (through the implicit ~CLevelScriptBase<T>), operator delete 0x00BFE9BC.
// Layout: Ego_r.pdb CQS_ScytheInfoScript (members MissionSucceeded, cs_args, cs_chars; 128 bytes on the donor base) is native 0x64 (the Alloc
//   0x00E2AB00 news 0x64 bytes): CLevelScriptBase<T> 0x48, MissionSucceeded +0x48, cs_args +0x4C, cs_chars +0x58 (STLport maps, 12 bytes).
//   No engine/ header for CQS_ScytheInfoScript: the class is modelled here in the landed siblings' shape (CQS_GuardianSisterInfoScript ??_G
//   0x00E267C0: a CLevelScriptBase<CQ_SunnyvaleMasterData> level script; the entity scripts of this class cast PMasterData to
//   CQ_SunnyvaleMasterData*), its base from the shared engine/CLevelScriptBase.h.
// TU: VC7.1 writes the function beside the class table; the file of 0x00E299F0 emits both and is included with no code of its own.
#include "../src/compiled/00/e2/NScriptCQSScytheInfoScript_CQS_ScytheInfoScript_00e299f0.cpp"

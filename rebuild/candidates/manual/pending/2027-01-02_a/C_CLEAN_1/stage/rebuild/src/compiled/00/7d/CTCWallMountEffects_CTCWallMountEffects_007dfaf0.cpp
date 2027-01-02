// CTCWallMountEffects::~CTCWallMountEffects() -- implicit component destructor: destroy CreaturePerformingAction (+0x14), release PDef (+0xc), then CTCBase::~CTCBase (tail jump)
// Leaf: ??1CTCWallMountEffects@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007DFAF0, 43 bytes: push esi ; mov esi,ecx ; lea ecx,[esi+14h] ; call 0x00A01C10 ;
//   mov ecx,[esi+0Ch] ; test ecx,ecx ; je ; dec dword ptr [ecx+4] ; jne ; mov eax,[ecx] ; call [eax+4] ;
//   mov dword ptr [esi+0Ch],0 ; mov ecx,esi ; pop esi ; jmp 0x00686830.
// Identity (proven): the only caller is 0x007DFAD0 (call at 0x007DFAD3), slot 0 (scalar deleting destructor) of vtable
//   0x0126FC84, whose RTTI is .?AVCTCWallMountEffects@@ (rtti-vtables.tsv); RTTI base CTCWallMountEffects : CTCBase.
//   Ego_r.pdb lists CTCWallMountEffects' Alloc, ctor ??0CTCWallMountEffects@@QAE@AAVCThing@@@Z, OnInitialActivate ... ??_E and
//   NO destructor (FableWin.pdb, debug, has the generated ??1CTCWallMountEffects@@UAE@XZ): compiler-generated, hence no
//   vtable store and the straight tail jump to CTCBase::~CTCBase 0x00686830. The manifest label
//   "CCreatureAction_PerformExpressionExtended::~CCreatureAction_PerformExpressionExtended" is propagated.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (CreaturePerformingAction's base, out of line), the
//   def's virtual slot 1 (CIVCountedPointeeBase::Delete, `call [eax+4]`) at count zero, CTCBase::~CTCBase 0x00686830.
// Option S thin row: VC7.1 writes the function in the object of the constructor 0x007DF610, included below; no code of its own.
#include "../src/compiled/00/7d/CTCWallMountEffects_CTCWallMountEffects_007df610.cpp"

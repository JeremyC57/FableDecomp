// CTCFishingRod::~CTCFishingRod() -- implicit component destructor: release the def pointer PDef (+0xc), then CTCBase::~CTCBase (tail jump)
// Leaf: ??1CTCFishingRod@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E24D0, 35 bytes: push esi ; mov esi,ecx ; mov ecx,[esi+0Ch] ; test ecx,ecx ; je ;
//   dec dword ptr [ecx+4] ; jne ; mov eax,[ecx] ; call [eax+4] ; mov dword ptr [esi+0Ch],0 ; mov ecx,esi ; pop esi ;
//   jmp 0x00686830.
// Identity (proven): the only caller is 0x007E24B0 (call at 0x007E24B3), slot 0 (scalar deleting destructor) of vtable
//   0x01270104, whose RTTI is .?AVCTCFishingRod@@ (rtti-vtables.tsv); RTTI base CTCFishingRod : CTCBase. Ego_r.pdb lists
//   CTCFishingRod's Alloc, ctor ??0CTCFishingRod@@QAE@AAVCThing@@@Z, GetInterfaceType and GetClassTypeName and NO destructor
//   (FableWin.pdb, debug, has the generated ??1CTCFishingRod@@UAE@XZ): the destructor is compiler-generated, hence no vtable
//   store (VC7.1 drops it in an implicit destructor) and the straight tail jump to CTCBase::~CTCBase 0x00686830.
//   The manifest label "C3DAnimationBlendState::~C3DAnimationBlendState" is propagated from the byte-identical twin family.
// Callees: the def's virtual slot 1 (CIVCountedPointeeBase::Delete, `call [eax+4]`) when the count drops to zero,
//   CTCBase::~CTCBase 0x00686830 (tail jump).
// Option S thin row: VC7.1 writes the function in the object of the constructor 0x007E2450, included below; no code of its own.
#include "../src/compiled/00/7e/CTCFishingRod_CTCFishingRod_007e2450.cpp"

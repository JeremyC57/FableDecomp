// CThingSoundEmitter::`scalar deleting destructor' (??_G) -- ~CThingSoundEmitter 0x00836A50, then CThing::operator delete 0x004C73B0 when bit 0 is set
// Leaf: ??_GCThingSoundEmitter@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00836C10, 28 bytes: push esi ; mov esi,ecx ; call 0x00836A50 ; test [esp+8],1 ; je ;
//   mov ecx,esi ; call 0x004C73B0 ; mov eax,esi ; pop esi ; ret 4. ??_7CThingSoundEmitter 0x01272C24 slot 0 (the vftable's only reference).
// Respell (agent BEH24, 2026-12-06, the 0x004C9030 unit): was the made-up ?ScalarDeletingDestructor@CThingSoundEmitter@@QAEPAXI@Z over a local
//   model whose comment named the callees wrongly (0x00838A00 is ~CThingGameObject; retail calls 0x00836A50). Thin row of the ctor row 0x008367B0
//   (Option S): the ctor TU emits ??_7CThingSoundEmitter and this ??_G in the call form, because it defines neither ~CThingSoundEmitter nor
//   CThing::operator delete (FABLE_RETAIL_CTHING_OPERATORDELETE declares ??3CThing@@KIXPAX@Z). The precedents: 0x00838740 ??_GCThingNoise,
//   0x00529A40 ??_GCThingVillage.
#include "../src/compiled/00/83/CThingSoundEmitter_CThingSoundEmitter_008367b0.cpp"

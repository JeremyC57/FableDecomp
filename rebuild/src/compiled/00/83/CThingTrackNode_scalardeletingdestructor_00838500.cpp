// CThingTrackNode::`scalar deleting destructor' (??_G) -- ~CThingTrackNode inlined (vptr store, ~CCharString on TrackName, ~CThingGameObject
//   0x00838A00), then CThing::operator delete 0x004C73B0 when bit 0 is set
// Leaf: ??_GCThingTrackNode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00838500, 47 bytes: push esi ; mov esi,ecx ; lea ecx,[esi+0E8h] ; mov [esi],0x01272CE4 ;
//   call 0x0099EAE0 ; mov ecx,esi ; call 0x00838A00 ; test [esp+8],1 ; je ; mov ecx,esi ; call 0x004C73B0 ; mov eax,esi ; pop esi ; ret 4.
//   ??_7CThingTrackNode 0x01272CE4 slot 0 (the vftable's only reference).
// Port (agent BEH25, 2026-12-06, the 0x00837C70 unit): was a local model; now a thin row of the destructor row 0x00836D00 (Option S, the same
//   retail TU): that TU defines ~CThingTrackNode (engine/CThingTrackNode.h _OVERRIDES), emits ??_7CThingTrackNode and this ??_G with the
//   destructor inlined, and reaches ??3CThing@@KIXPAX@Z through FABLE_RETAIL_CTHING_OPERATORDELETE. Self unchanged (Ego_d, one PDB set).
#include "../src/compiled/00/83/CThingTrackNode_CThingTrackNode_00836d00.cpp"

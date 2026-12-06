// CThingObject::`scalar deleting destructor' (??_G) -- the compiler-generated ~CThingObject (0x007042A0, out of line) then CThing::operator
//   delete 0x004C73B0 when bit 0 is set
// Leaf: ??_GCThingObject@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00704280, 28 bytes: push esi ; mov esi,ecx ; call 0x007042A0 ; test [esp+8],1 ; je ;
//   mov ecx,esi ; call 0x004C73B0 ; mov eax,esi ; pop esi ; ret 4. ??_7CThingObject 0x01264DCC slot 0.
// Port (agent BEH27, 2026-12-06, the 0x007031C0 unit): was a local CThingObject model with a made-up __fastcall self
//   ?CThingObject_scalar_deleting_destructor@@YIPAXPAVCThingObject@@HI@Z (binding 0x007042A0 / 0x004C73B0 as made-up Destroy / Free); now a thin
//   row of the ctor row 0x007031C0, whose TU emits ??_7CThingObject and this ??_G (both PDB type records: ~CThingObject public virtual
//   compiler-generated, so the implicit dtor stays out of line: the CDefPointer PDef release), reaching ??3CThing@@KIXPAX@Z through
//   FABLE_RETAIL_CTHING_OPERATORDELETE. ??_GCThingObject@@UAEPAXI@Z: FableWin.pdb, one PDB set.
#include "../src/compiled/00/70/CThingObject_CThingObject_007031c0.cpp"

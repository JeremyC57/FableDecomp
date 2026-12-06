// CThingSwitch::`scalar deleting destructor' (??_G) -- the compiler-generated ~CThingSwitch inlined (no vptr store: ~CCharString on
//   TriggerableObjectScriptName +0xE0 then EnvironmentDef +0xD4, ~CThingGameObject 0x00838A00), then CThing::operator delete 0x004C73B0
//   when bit 0 is set
// Leaf: ??_GCThingSwitch@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00529BA0, 52 bytes: push esi ; mov esi,ecx ; lea ecx,[esi+0E0h] ; call 0x0099EAE0 ;
//   lea ecx,[esi+0D4h] ; call 0x0099EAE0 ; mov ecx,esi ; call 0x00838A00 ; test [esp+8],1 ; je ; mov ecx,esi ; call 0x004C73B0 ;
//   mov eax,esi ; pop esi ; ret 4. ??_7CThingSwitch 0x012453FC slot 0.
// Port (agent BEH26, 2026-12-06, the 0x00529B00 unit): was local CCharString / CThingGameObject / CThingSwitch models behind a made-up
//   NewThingSwitch factory (strict headers: HEADER_POLICY); now a thin row of the ctor row 0x00529B00, whose TU (retail's: the ctor and this
//   ??_G sit together at 0x00529B00..0x00529BD3) emits ??_7CThingSwitch and this ??_G with the implicit destructor inlined (Ego_r + FableWin
//   type records: ~CThingSwitch public virtual compiler-generated), and reaches ??3CThing@@KIXPAX@Z through FABLE_RETAIL_CTHING_OPERATORDELETE.
//   ??_GCThingSwitch@@UAEPAXI@Z: FableWin.pdb (0x01D3F7C0), one PDB set; the Leaf line was the truncated `??_GCThingSwitch`.
#include "../src/compiled/00/52/CThingSwitch_CThingSwitch_00529b00.cpp"

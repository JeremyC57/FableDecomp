// CNavigatorSwitch::SendMessage012b4168() -- hands a temporary CSoundResourceResetVisitor to virtual slot 10 of the list embedded at +0x38, which resets the peak of each sound resource
// Leaf: ?SendMessage012b4168@CNavigatorSwitch@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A700, 65 bytes, thiscall, EH state 0 while the visitor lives.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; mov dword ptr [esp],offset CSoundResourceResetVisitor::`vftable' ; mov eax,[ecx+0x38] ; add ecx,0x38 ; lea edx,[esp] ; push edx ; mov dword ptr [esp+10h],0 ; call [eax+0x28] ; mov ecx,[esp+4] ; mov fs:[0],ecx ; add esp,10h ; ret
// Identity (descriptive; libpk has no PDB or RTTI): the only caller 0x00C2A890, landed as CNavigatorSwitch::SendStateAndReset, calls it by this name.
//   The temporary is the 4-byte visitor of table 0x012B4168, whose slot 0 is 0x00C2A450, landed as CSoundResourceResetVisitor::Visit.
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the self was ?OnActivate@CActivator_00c2a700@@QAEXXZ and the visitor CParam_012b4168.
#include "libpk/CResourceVisitors.h"   // the visitors and CNavigatorSwitch (descriptive libpk models)

void CNavigatorSwitch::SendMessage012b4168()
{
    CSoundResourceResetVisitor visitor;
    m_soundResources.Receive(&visitor);
}

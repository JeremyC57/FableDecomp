// CSoundEventSet::FindWithBank(CStreamSoundBank* bank) -- run the visitor 0x012B3840 over the pooled resources of the set and return the resource it found, null when there is none
// Leaf: ?FindWithBank@CSoundEventSet@@QAEPAVCPooledResource@@PAVCStreamSoundBank@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C21F50, 79 bytes, thiscall `ret 4`, EH-framed.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,0Ch ; mov edx,[argument] ; xor eax,eax ; mov dword ptr [esp],offset vtable ; mov [esp+4],eax ; mov [esp+8],edx ; lea edx,[esp] ; mov [esp+14h],eax ; mov eax,[ecx] ; push edx ; call [eax+0x28] ; mov ecx,[esp+0Ch] ; mov eax,[esp+4] ; mov fs:[0],ecx ; add esp,18h ; ret 4
// Identity: the only caller CSoundEventManager::ReleaseBank 0x00C12140 repeats it on its event set until null and clears the bank pointer (+0x20) of each resource;
//   slot 0 of the visitor compares that pointer. Was the stand-in CChunkedFileRawDataChunk_00c21f50::WriteToFile_00c21f50. libpk has no PDB or RTTI; the names are descriptive.
// Shape: the visitor has an inline constructor (the zero is shared with the EH state 0 store) and an inline destructor that calls nothing; the set is itself the list
//   of pooled resources (virtual slot 10 = ForEach).
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_CSOUNDEVENTSET_FINDWITHFIELD
#define FABLE_RETAIL_CSOUNDEVENTSET_BANK_VISITORS
#include "libpk/CSoundEventSet.h"
#include "libpk/CSoundEventSetVisitors.h"

CPooledResource* CSoundEventSet::FindWithBank(CStreamSoundBank* bank)
{
    CFindResourceByBankVisitor visitor(bank);
    ForEach(&visitor);
    return visitor.m_pFound;
}

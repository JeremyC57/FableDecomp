// CSoundEventSet::FindWithField10(void* key) -- run the visitor 0x012B3848 over the pooled resources of the set and return the resource it found, null when there is none
// Leaf: ?FindWithField10@CSoundEventSet@@QAEPAVCPooledResource@@PAX@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C21FF0, 79 bytes, thiscall `ret 4`, EH-framed.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,0Ch ; mov edx,[argument] ; xor eax,eax ; mov dword ptr [esp],offset vtable ; mov [esp+4],eax ; mov [esp+8],edx ; lea edx,[esp] ; mov [esp+14h],eax ; mov eax,[ecx] ; push edx ; call [eax+0x28] ; mov ecx,[esp+0Ch] ; mov eax,[esp+4] ; mov fs:[0],ecx ; add esp,18h ; ret 4
// Identity: the landed caller CSoundEventManager::StopEventsWithField10 0x00C12460 binds this name and libpk/CSoundEventSet.h declares it; the row had the stand-in
//   CChunkedFileRawDataChunk_00c21ff0::WriteToFile_00c21ff0. libpk has no PDB or RTTI; the names are descriptive.
// Shape: the visitor has an inline constructor (the zero is shared with the EH state 0 store) and an inline destructor that calls nothing; the set is itself the list
//   of pooled resources (virtual slot 10 = ForEach).
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_CSOUNDEVENTSET_FINDWITHFIELD
#include "libpk/CSoundEventSet.h"
#include "libpk/CSoundEventSetVisitors.h"

CPooledResource* CSoundEventSet::FindWithField10(void* key)
{
    CFindResourceByEmitterVisitor visitor((unsigned int)key);
    ForEach(&visitor);
    return visitor.m_pFound;
}

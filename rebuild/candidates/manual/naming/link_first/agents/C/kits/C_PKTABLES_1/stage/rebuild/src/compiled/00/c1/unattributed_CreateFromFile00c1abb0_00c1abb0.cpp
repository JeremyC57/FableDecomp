// PKCDefaultFileManager::Open(const unsigned short*) -- slot 0 of the class table 0x012B30E4: opens the file and gives back a new CDefaultAudioFile for its key, 0 when the file cannot be opened
// Leaf: ?Open@PKCDefaultFileManager@@UAEPAVCAudioFile@@PBG@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ?CreateFromFile@CSBAgentsFactory_00c1abb0@@QAEPAUCSBAgents@@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1ABB0, oracle length 123 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov ecx,[name] ; lea eax,[name] ; push eax ; push ecx ; mov ecx,esi ; call Resolve ; test al,al ; je null ; push 0Ch ; call operator new ; add esp,4 ; mov [esp+4],eax ; test eax,eax ; mov dword ptr [esp+10h],0 ; je null ; mov edx,[name] ; push edx ; push esi ; mov ecx,eax ; call CDefaultAudioFile::CDefaultAudioFile ; pop esi ; mov ecx,[esp+4] ; mov fs:[0],ecx ; add esp,10h ; ret 4 ; null: mov ecx,[esp+8] ; xor eax,eax ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 4
// Name (kit C_PKTABLES_1): the table is the one of PKCDefaultFileManager (class name from the library's own trace text), slot 0 is the Open of the base PKCFileManager; Open is descriptive.
// Callees: PKCDefaultFileManager::OpenFile 0x00C1A510, operator new 0x00BFEA1A, CDefaultAudioFile::CDefaultAudioFile 0x00C32FC0.
// The two failure paths share one epilogue; the argument is read again after the call because its address went out (the key takes the place of the name).
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#include "libpk/PKCDefaultFileManager.h"
#include "libpk/CDefaultAudioFile.h"

CAudioFile* PKCDefaultFileManager::Open(const unsigned short* name)
{
    if (!OpenFile(name, reinterpret_cast<unsigned long*>(&name)))
        return 0;
    return new CDefaultAudioFile(this, reinterpret_cast<unsigned long>(name));
}

// Flags:    /EHsc
// CTCHeroExperience_00c133d0::ResolveSuitEntry(void*, void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, -1 when the suit map at +0x68 of the owner at +4 does not know the key (@ 0x00C196A0), else the entry resolved out of line with the second argument (@ 0x00C13310); the result survives the lock's destructor in esi
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C133D0, oracle length 159 bytes. Built under /EHsc.
// Retail bytes:  ... mov eax,[key] ; mov ecx,[esi+4] ; mov ecx,[ecx+68h] ; push eax ; mov dword ptr [esp+18h],0 ; call CClothingSuitMap::Find ; test eax,eax ; jne hit ; ... or eax,-1 ; ... ret 8 ; hit: mov edx,[arg] ; push edx ; push eax ; mov ecx,esi ; call ResolveEntry ; ...
// The map's find is the one used by the clothing-suit queries landed at 0x00C19B70 / 0x00C19C10.
// The manifest label is propagated; the class is named by address.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


class CNamedEntry;
struct SObjectKey;
class CObjectMap { public:                         // the libpk object map (landed 0x00C196A0)
    CNamedEntry* Find(const SObjectKey* key);     // 0x00C196A0
};

struct CEntry_00c133d0;
struct CClothingSuitMap_00c133d0 {
};

struct COwner_00c133d0 {
    unsigned char _pad[0x68];
    CClothingSuitMap_00c133d0* m_pSuitMap; // +0x68
};

struct CTCHeroExperience_00c133d0 {
    unsigned char _pad[4];
    COwner_00c133d0* m_pOwner;             // +4
    long ResolveEntry(CEntry_00c133d0* entry, void* argument);   // 0x00C13310
    long ResolveSuitEntry(void* key, void* argument);
};

long CTCHeroExperience_00c133d0::ResolveSuitEntry(void* key, void* argument)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CEntry_00c133d0* entry = reinterpret_cast<CEntry_00c133d0*>(reinterpret_cast<CObjectMap*>(m_pOwner->m_pSuitMap)->Find(reinterpret_cast<const SObjectKey*>(key)));
    if (!entry)
        return -1;
    return ResolveEntry(entry, argument);
}

// Leaf: ?ResolveSuitEntry@CTCHeroExperience_00c133d0@@QAEJPAX0@Z
// Flags: /O2 /Oy /W3 /EHsc
// CTCHeroExperience_00c133d0::ResolveSuitEntry(void*, void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, -1 when the suit map at +0x68 of the owner at +4 does not know the key (@ 0x00C196A0), else the entry resolved out of line with the second argument (@ 0x00C13310); the result survives the lock's destructor in esi
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C133D0, oracle length 159 bytes. Built under /EHsc.
// Retail bytes:  ... mov eax,[key] ; mov ecx,[esi+4] ; mov ecx,[ecx+68h] ; push eax ; mov dword ptr [esp+18h],0 ; call CClothingSuitMap::Find ; test eax,eax ; jne hit ; ... or eax,-1 ; ... ret 8 ; hit: mov edx,[arg] ; push edx ; push eax ; mov ecx,esi ; call ResolveEntry ; ...
// The map's find is the one used by the clothing-suit queries landed at 0x00C19B70 / 0x00C19C10.
// The manifest label is propagated; the class is named by address.
// Naming (NE3, 2026-12-22): the call of 0x00C13310 takes that function's name, CSoundEventManager::PlaySoundList (was a member ResolveEntry of this row's own class). Nothing else changes.
#define FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


struct CEntry_00c133d0;
struct CClothingSuitMap_00c133d0 {
    CEntry_00c133d0* Find(void* key);      // 0x00C196A0
};

struct COwner_00c133d0 {
    unsigned char _pad[0x68];
    CClothingSuitMap_00c133d0* m_pSuitMap; // +0x68
};


struct CTCHeroExperience_00c133d0 {
    unsigned char _pad[4];
    COwner_00c133d0* m_pOwner;             // +4
    long ResolveSuitEntry(void* key, void* argument);
};

long CTCHeroExperience_00c133d0::ResolveSuitEntry(void* key, void* argument)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CEntry_00c133d0* entry = m_pOwner->m_pSuitMap->Find(key);
    if (!entry)
        return -1;
    return reinterpret_cast<CSoundEventManager*>(this)->PlaySoundList(reinterpret_cast<CObject_00c196a0*>(entry), *static_cast<const LHA::CEventPlayOptions*>(argument));
}
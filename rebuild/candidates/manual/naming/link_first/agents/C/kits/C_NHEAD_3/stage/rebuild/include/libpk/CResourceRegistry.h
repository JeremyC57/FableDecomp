#ifndef FABLE_LIBPK_CRESOURCEREGISTRY_H
#define FABLE_LIBPK_CRESOURCEREGISTRY_H
// The two registries of the atmosphere system: the map system (its members are four lists) and the registry of the emitters (two lists).
// Descriptive names (libpk has no PDB or RTTI); each list is told by the table its constructor stores.
#include <stddef.h>
#include "fable_compiler.h"
#include "libpk/CResourceLists.h"                          // CResourceWorld and its lists
#include "libpk/CGridCursorList.h"
#include "libpk/CEmitterLists.h"
class PKCDeferredBank;                                     // libpk/CSoundAtmos.h
class CSoundAtmos;
namespace LHA { class CGameMap; class CVector; }
// The map system of the atmospheres (constructor 0x00C2A8C0, destructor 0x00C2A9B0, 0xD4 bytes).
class CResourceRegistry {
public:
    CResourceRegistry(PKCDeferredBank* system, LHA::CGameMap* map);     // 0x00C2A8C0
    ~CResourceRegistry();                                               // 0x00C2A9B0
    int AddEntry(CSoundAtmos* atmos, unsigned int id, float a, float b, float c, float d, float e);   // 0x00C2A490
    void SetEntryValue(unsigned long handle, float gain);               // 0x00C2A300
    bool HasEntry(unsigned long handle);                                // 0x00C2A320
    void ReleaseByKey(unsigned long handle);                            // 0x00C2A6D0
    void ReleaseOwnerEntries(void* owner);                              // 0x00C2A640
#ifdef FABLE_RETAIL_CRESOURCEREGISTRY_RELEASE_ENTRY
    void ReleaseEntry(CResourceWorld* entry);                           // opt-in (row 0x00C2A5C0)
#endif
#ifdef FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS                              // opt-in (kit C_NHEAD_3): with the full CSoundResource
    CSoundResource* AcquireSound(unsigned int number);                 // 0x00C2A3D0
    void ReleaseSound(CSoundResource* sound);                           // 0x00C2A600
#endif
    PKCDeferredBank* m_pSystem;                                         // +0x00
    bool m_bDirty;                                                      // +0x04 look at every map again
    CGridCursorList m_cursors;                                          // +0x08
    CResourceSoundList m_sounds;                                        // +0x38
    CResourceKeyIndex m_byHandle;                                       // +0x68
    CResourceOwnerIndex m_byOwner;                                      // +0x98
    float m_blendTime;                                                  // +0xC8
    bool m_bMuted;                                                      // +0xCC
    bool m_bFrozen;                                                     // +0xCD
    bool m_bSFXRangeOverrides;                                          // +0xCE
    LHA::CGameMap* m_pGameMap;                                          // +0xD0
};
// What the atmospheres have started and what still plays (constructor 0x00C2BD90, destructor 0x00C2BE10, 0x64 bytes).
class CInstanceRegistry {
public:
    CInstanceRegistry(PKCDeferredBank* system);                         // 0x00C2BD90
    void Update();                                                      // 0x00C2BCA0
    ~CInstanceRegistry();                                               // 0x00C2BE10
    long CreateInstance(CSoundAtmos* atmos, long handle, long id, float gain, const LHA::CVector* position, bool a, bool b);   // 0x00C2BB10
    void DestroyInstance(CSoundEmitter* emitter);                       // 0x00C2BAF0
    void DestroyOwnerInstances(void* owner);                            // 0x00C2BC10
    PKCDeferredBank* m_pSystem;                                         // +0x00
    CEmitterSourceIndex m_bySource;                                     // +0x04
    CEmitterKeyIndex m_byKey;                                           // +0x34
};
FABLE_STATIC_ASSERT_AT(48, offsetof(CResourceRegistry, m_blendTime) == 0xc8);
FABLE_STATIC_ASSERT_AT(49, sizeof(CResourceRegistry) == 0xd4);
FABLE_STATIC_ASSERT_AT(50, sizeof(CInstanceRegistry) == 0x64);
#endif // FABLE_LIBPK_CRESOURCEREGISTRY_H

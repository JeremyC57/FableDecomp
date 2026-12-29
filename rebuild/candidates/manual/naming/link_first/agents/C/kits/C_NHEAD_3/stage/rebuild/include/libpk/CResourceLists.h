#ifndef FABLE_LIBPK_CRESOURCELISTS_H
#define FABLE_LIBPK_CRESOURCELISTS_H
// The lists of the resource registry (constructor 0x00C2A8C0) and of one emitter's sounds: sound resources and resource entries. Descriptive names
// (libpk has no PDB or RTTI). Each class is told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list that
// owns the container (slots 0 to 3 the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#define FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#endif
#ifndef FABLE_RETAIL_PKCTRUNKEYEDLIST
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#endif
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"

#include "libpk/CAmbientSoundList.h"                       // CSoundResource and the list of the sounds of one emitter
// One place of a sound in a map: made by the map system, at most one for each handle.
#ifdef FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
class CAllocationRegistry;
struct CGridCursor;
#endif
struct CResourceWorld;
class CResourceWorldList : public PKCTRUnkeyedList<CResourceWorld> {   // table 0x012B51F0, over 0x012B5238
public:
    CResourceWorldList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CResourceWorld>(&m_tree), m_tree(allocator) { }
    virtual ~CResourceWorldList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};
#ifdef FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#include "libpk/CAmbientEmitterList.h"        // CAllocationRegistry
#include "libpk/CFloatPair.h"
#include "engine/CAmbientCube.h"
#endif
struct CResourceWorld {
    const unsigned long& GetHandle() const { return m_handle; }        // the key of CResourceKeyIndex (comparators 0x00C2B460 to 0x00C2B4C0)
    void* const& GetOwner() const { return m_pOwner; }                 // the key of CResourceOwnerIndex (comparators 0x00C2B5C0 to 0x00C2B620)
#ifdef FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
    CResourceWorld(CGridCursor* cursor, void* owner, unsigned long handle, float gain, float c, long d, long e);   // 0x00C364A0
    ~CResourceWorld();                                                  // 0x00C36590
    void AllocateForAll();                                              // 0x00C362F0
#ifdef FABLE_RETAIL_CRESOURCEWORLD_SETORIGIN   // opt-in (kit C_PKTABLES_5)
    void SetOrigin(const C3DVector& origin);                            // 0x00C361F0
    void ApplyFalloff();                                                // 0x00C36210
#endif
    void FreeAllocation(void* definition);                              // 0x00C36290
    CGridCursor* m_pCursor;                                             // +0x00
#else
    unsigned char _pad00[4];
#endif
    void* m_pOwner;                                                     // +0x04
    unsigned long m_handle;                                             // +0x08
#ifdef FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
    long m_0c;                                                          // +0x0C
    long m_10;                                                          // +0x10
    CAllocationRegistry m_entries;                                      // +0x14 the emitters of the place
#ifdef FABLE_RETAIL_CRESOURCEWORLD_DISTANCE_RANGE
    // Opt-in (kit C_NHEAD_3, row 0x00C36210): the name that CAmbientZone (libpk/CAmbientEvent.h) has for the same pair. No layout change.
    CFloatPair m_distanceRange;                                         // +0x44 X the near distance (1.0f from the constructor), Y the far one
#else
    CFloatPair m_44;                                                    // +0x44
#endif
    CAmbientCube m_cube;                                                // +0x4C
#else
    unsigned char _pad0c[0x154];
#endif
    float m_gain;                                                       // +0x160
#ifdef FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
    float m_164;                                                        // +0x164
#endif
};

class CResourceSoundList : public PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber> {   // table 0x012B4268, over 0x012B4388
public:
    CResourceSoundList(PKCTRAllocator* allocator) : PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>(&m_tree), m_tree(allocator) { }
    virtual ~CResourceSoundList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CResourceKeyIndex : public PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle> {   // table 0x012B42B0, over 0x012B43D0
public:
    CResourceKeyIndex(PKCTRAllocator* allocator) : PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>(&m_tree), m_tree(allocator) { }
    virtual ~CResourceKeyIndex() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CResourceOwnerIndex : public PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner> {   // table 0x012B42F8, over 0x012B4418
public:
    CResourceOwnerIndex(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>(&m_tree), m_tree(allocator) { }
    virtual ~CResourceOwnerIndex() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CRESOURCELISTS_H

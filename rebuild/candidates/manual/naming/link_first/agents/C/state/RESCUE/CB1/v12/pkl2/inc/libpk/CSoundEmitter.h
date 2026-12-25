#ifndef FABLE_LIBPK_CSOUNDEMITTER_H
#define FABLE_LIBPK_CSOUNDEMITTER_H
// The sound emitter of libpk (table 0x012B5370, constructor 0x00C37C90, destructor 0x00C37DA0) and the visitor that it sends over the items of its source.
// Descriptive names (libpk has no PDB or RTTI, and the GameCODA SDK does not name these classes). CSoundEmitter is the landed name (0x00C37AD0); its slots
// have the names of the interface, libpk/CSoundControl.h.
#ifndef FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23  // the emitter copies a position as four words (0x00C37CD7)
#endif
#ifdef FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#include "libpk/CSoundEventLists.h"                         // CSoundControlList; first, because its switches shape libpk/CSoundPosition.h
#endif
#include "libpk/PKCTRList.h"
#include "libpk/CAllocateVisitor.h"                         // CVtable_012b465c, the abstract visitor
#include "libpk/CSoundPosition.h"
#include "libpk/CSoundControl.h"
#ifdef FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#include "libpk/CAmbientSourceList.h"
#endif

class CSoundEmitter;
class CInstanceRegistry;                                    // libpk/CResourceRegistry.h

class CCreateEntryVisitor : public CVtable_012b465c {       // table 0x012B528C
public:
    CCreateEntryVisitor(CSoundEmitter* emitter);            // 0x00C37BD0
    virtual void Visit(void* item);                         // 0x00C379F0
    virtual ~CCreateEntryVisitor();                         // 0x00C37F10, deleting destructor 0x00C37F20
    CSoundEmitter* m_pEmitter;                              // +0x04
};

// The items of a source. PKCTRList<T> is abstract; a member needs a list with its four comparators.
class CEmitterSourceItems : public PKCTRList<void> {
public:
    virtual int IsEqual(const void* a, const void* b) const;
    virtual int IsLess(const void* a, const void* b) const;
    virtual int IsKeyEqual(const void* key, const void* item) const;
    virtual int IsKeyLess(const void* key, const void* item) const;
};
struct CEmitterSource {                                     // the object that the emitter plays
    unsigned char _pad00[8];
    CEmitterSourceItems m_items;                            // +0x08 (only slot 10, ForEach, is proven here)
};

struct SEmitterSourceItem {                                 // an item of a source, as the visitor of 0x00C2BAB0 reads it
    void* Unrecovered00;
    CEmitterSource* m_pSource;                              // +0x04
};

class CEmitterKey {                                         // +0x08 of an emitter as one value: the source, then the handle
public:
#ifdef FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
    CEmitterKey(CEmitterSource* source, long handle);       // 0x00C38330
    ~CEmitterKey();                                         // 0x00C38350: empty, but called in Fable.exe
#endif
    unsigned long Low, High;
};
bool __fastcall operator==(const CEmitterKey& a, const CEmitterKey& b);     // 0x00C38360
bool __fastcall operator<(const CEmitterKey& a, const CEmitterKey& b);      // 0x00C38380

class CSoundEmitter : public CSoundControl {
public:
    virtual const unsigned long& GetIndexSlot() const;                                                       // 0x00C38320
    virtual void EventStop(CSoundEventManager* manager);                                                     // 0x00C37A00
    virtual void SetUserGain(CSoundEventManager* manager, float gain);                                       // 0x00C37A10
    virtual void SetUserPitch(CSoundEventManager* manager, float pitch);                                     // 0x00C37A20
    virtual void EventRelease(CSoundEventManager* manager);                                                  // 0x00C37A30
    virtual void Set3DPosition(CSoundEventManager* manager, const CSoundPosition& position);                 // 0x00C37A40
    virtual void SetPositionParameters(CSoundEventManager* manager, float first, float second);              // 0x00C37A70
    virtual void ApplyPan(CSoundEventManager* manager, float pan);                                           // 0x00C37A80
    virtual bool GetPositionFlag(CSoundEventManager* manager);                                               // 0x00C37980
    virtual float GetPosition(CSoundEventManager* manager, long* remaining);                                 // 0x00C37A90
    virtual long GetPlaybackKind(CSoundEventManager* manager);                                               // 0x00C37AC0
    virtual bool QueryPlaying(CSoundEventManager* manager);                                                  // 0x00C37AB0
    CEmitterSource* const& GetSource() const { return reinterpret_cast<CEmitterSource* const&>(m_key.Low); } // the key of CEmitterSourceIndex (libpk/CEmitterLists.h)
    const CEmitterKey& GetEmitterKey() const { return m_key; }                                               // the key of CEmitterKeyIndex
    void SyncVoice3D();                                     // 0x00C37AD0
    void CreateEntry(void* item);                           // 0x00C37990
    void DestroyEntry(void* definition);                    // 0x00C37B90
    void CreateEntriesForSource();                          // 0x00C37C40
#ifdef FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
    CSoundEmitter(CInstanceRegistry* owner, CEmitterSource* source, long id, long handle, float gain, const CSoundPosition* position, bool sendGain, bool sendPosition);   // 0x00C37C90
    ~CSoundEmitter();                                       // 0x00C37DA0
#endif
    CInstanceRegistry* m_pOwner;                            // +0x04
    CEmitterKey m_key;                                      // +0x08
    float m_gain;                                           // +0x10
    CSoundPosition m_position;                              // +0x14
    bool m_positionDirty;                                   // +0x24
#ifdef FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
    CAmbientSourceList m_entries;                           // +0x28
#else
    unsigned char _pad28[0x30];
#endif
    unsigned long m_id;                                     // +0x58
    long m_flags;                                           // +0x5C
};
#ifdef FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
// Every emitter is also in the control list of the sound system's event manager (its event set at +0x2C, the list at +0xD8 of the set, constructor 0x00C222D0).
#include "libpk/CSoundAtmos.h"                              // PKCDeferredBank
struct CSoundEventManagerControls {                         // CSoundEventManager up to that list
    unsigned char _00[0x104];
    CSoundControlList m_controls;                           // +0x104
};
struct CSoundSystemControls {                               // CSoundSystem up to its event manager
    unsigned char _00[0x38];
    CSoundEventManagerControls* m_pEvents;                  // +0x38
};
inline CSoundControlList& GetSoundControls(const PKCDeferredBank* system) { return reinterpret_cast<CSoundSystemControls*>(system->m_pSoundSystem)->m_pEvents->m_controls; }
#endif
#endif // FABLE_LIBPK_CSOUNDEMITTER_H

#ifndef FABLE_LIBPK_CAMBIENTEVENT_H
#define FABLE_LIBPK_CAMBIENTEVENT_H
#include "libpk/CGridCursorOwners.h"
#include "libpk/CSoundEventManager.h"
#include "engine/CAmbientCube.h"

class CPKArray {
public:
    unsigned long Capacity;
    unsigned long* Data;
    unsigned long Count;
    unsigned long GetCapacity() const;
    unsigned long GetCount() const;
    unsigned long GetRandom();
#ifdef FABLE_RETAIL_AMBIENT_EMITTER_ADDCELL
    void Add(unsigned long key);                      // 00C61BE0
#endif
#ifdef FABLE_RETAIL_AMBIENT_EMITTER_CLEARCELLS   // opt-in (kit C_PKTABLES_5)
    void RemoveAll();                                 // 00C61C50
#endif
};

#include "libpk/CFloatPair.h"
struct CIndexedValue {
    C2DVector Coordinates;
};
struct SPosition2D : CGridCellKey {
    void Add(const CIndexedValue& offset);
};
struct CSequenceItem {
    C2DVector Offset;
};
struct CAmbientScene {
    CGridCursor Grid;
    CSequenceItem* Lookup(unsigned long index);
};
#ifdef FABLE_RETAIL_AMBIENT_ZONE_PASS32
class CAmbientEmitter;
#ifdef FABLE_RETAIL_AMBIENT_EMITTER_VISITORS   // opt-in (row 0x00C36340): the visitor classes with their destructors declared as Fable.exe calls them
#include "libpk/CAmbientEmitterVisitors.h"
#else
struct CAmbientEmitterVisitor {
    virtual void Visit(CAmbientEmitter* emitter) = 0;
    virtual ~CAmbientEmitterVisitor() {}
};
struct CAmbientEmitterUpdateVisitor : CAmbientEmitterVisitor {
    virtual void Visit(CAmbientEmitter* emitter);
};
#endif
struct CAmbientEmitterCollection {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9();
    virtual void ForEach(CAmbientEmitterVisitor* visitor);
    unsigned char Unrecovered04[0x2c];
};
#endif
struct CAmbientZone {
    CAmbientScene* Scene;
    unsigned char Unrecovered04[8];
    CFloatPair HeightRange;
#ifdef FABLE_RETAIL_AMBIENT_ZONE_PASS32
    CAmbientEmitterCollection Emitters;
    void UpdateLevel(const C3DVector& factors);       // 00C36430
    void UpdateEmitters();                            // 00C36340
#ifdef FABLE_RETAIL_AMBIENT_ZONE_RESTART
    void ClearEmitterCells();                         // 00C36390
    void Restart();                                   // 00C36480
#endif
#else
    unsigned char Unrecovered14[0x30];
#endif
    CFloatPair DistanceRange;
    CAmbientCube Cube;
    float GainScale;
};
struct PKCFlagPatch {
    void* Vtable;
    unsigned short PitchMask, PitchValue;
    unsigned short GainMask, GainValue;
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params) const;
};
class PKCDeferredBank {
public:
    unsigned char Unrecovered00[0x78];
    PKCFlagPatch BasePatch, NormalPatch, AlternatePatch;
    long RangeStart, RangeEnd;
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange);
};
struct CAmbientBankLayer {
    unsigned char Unrecovered00[4];
    PKCDeferredBank* Parent;
    unsigned char Unrecovered08[0x30];
    PKCFlagPatch Patch;
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange);
};
struct CAmbientDef {
    unsigned char Unrecovered00[4];
    CAmbientBankLayer* Parent;
    unsigned char Unrecovered08[0x38];
    PKCFlagPatch Patch;
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange);
};
#ifdef FABLE_RETAIL_AMBIENT_VOLUME_PASS33
#include "libpk/PKCTRList.h"
class CUnprovenListItem_012b4190 {
public:
    unsigned char Unrecovered00[12];
    float Peak;
    void Accumulate(float);
};
struct CVtable_012b4150 : PKCTRItemVisitor<CUnprovenListItem_012b4190> {
    virtual ~CVtable_012b4150() {}
};
struct CAmbientVolumeVisitor : CVtable_012b4150 {
    explicit CAmbientVolumeVisitor(float);
    float Volume;
    virtual void Visit(CUnprovenListItem_012b4190*);
    virtual ~CAmbientVolumeVisitor();
};
#if defined(_MSC_VER) && defined(FABLE_RETAIL_VOLUME_VISITOR_CTOR_PASS33)
__declspec(noinline)
#endif
inline CAmbientVolumeVisitor::~CAmbientVolumeVisitor() {}
struct CAmbientVolumeList : PKCTRList<CUnprovenListItem_012b4190> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
};
#endif
class CAmbientEmitter {
public:
    CAmbientZone* Zone;
    CAmbientDef* Definition;
#ifdef FABLE_RETAIL_CAMBIENTEMITTER_LIST_KEY
    CAmbientDef* const& GetDefinition() const { return Definition; }   // opt-in: the key of CAllocationRegistry (libpk/CAmbientEmitterList.h)
#endif
#ifdef FABLE_RETAIL_AMBIENT_VOLUME_PASS33
    unsigned char Unrecovered08[0x50-8];
    CAmbientVolumeList Channels;
    unsigned char Unrecovered58[0x80-0x58];
    void UpdateVolume();
#elif defined(FABLE_RETAIL_AMBIENT_EVENT_RESCHEDULE)
    unsigned char Unrecovered08[0x18];
    CDueListView Events;                              // +20, the waiting events; its own container follows
    unsigned char Unrecovered24[0x80-0x24];
#else
    unsigned char Unrecovered08[0x78];
#endif
    CPKArray Cells;
#ifdef FABLE_RETAIL_AMBIENT_GAIN_PASS33
    float GetVolume() const;
    float GetAdjustedVolume(); // 00C44AB0 returns a float consumed by 00C44DC0.
#else
    float GetVolume() const;
#endif
#ifdef FABLE_RETAIL_AMBIENT_ZONE_PASS32
    void Update();                                    // 00C44E80
#endif
#ifdef FABLE_RETAIL_AMBIENT_EMITTER_ADDCELL
    void AddCell(unsigned long index);                // 00C44B50
#endif
#ifdef FABLE_RETAIL_AMBIENT_EMITTER_CLEARCELLS   // opt-in (kit C_PKTABLES_5)
    void ClearCells();                                // 00C44B40
#endif
};
class CPKVoiceHandle {
public:
#ifdef FABLE_RETAIL_AMBIENT_HANDLE_GAIN_PASS33
    void* SoundDefinition;
    unsigned long DueTime;
    bool Random;
    long Handle;
    void UpdateScaledParameter(CAmbientEmitter*);
#endif
    CGridListenerLink* GetContext(CAmbientEmitter* emitter);
    CSoundEventManager* GetEventManager(CAmbientEmitter* emitter);
};
class CAmbientEvent : public CPKVoiceHandle {
public:
#ifndef FABLE_RETAIL_AMBIENT_HANDLE_GAIN_PASS33
    void* SoundDefinition;
    unsigned long DueTime;
    bool Random;
    long Handle;
#endif
    CAmbientEvent(void* definition, bool random);
    void Trigger(CAmbientEmitter* emitter);
#ifdef FABLE_RETAIL_AMBIENT_EVENT_RESCHEDULE
    void Reschedule(CAmbientEmitter* emitter);       // 00C61CA0
#endif
};
FABLE_STATIC_ASSERT_AT(88,offsetof(CAmbientZone,DistanceRange)==0x44);
FABLE_STATIC_ASSERT_AT(89,offsetof(CAmbientZone,Cube)==0x4c);
FABLE_STATIC_ASSERT_AT(90,offsetof(CAmbientZone,GainScale)==0x160);
FABLE_STATIC_ASSERT_AT(91,offsetof(CAmbientEmitter,Cells)==0x80);
FABLE_STATIC_ASSERT_AT(92,sizeof(CAmbientEvent)==0x10);
#endif

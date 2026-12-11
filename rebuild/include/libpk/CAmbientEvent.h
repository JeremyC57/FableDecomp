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
struct CAmbientEmitterVisitor {
    virtual void Visit(CAmbientEmitter* emitter) = 0;
    virtual ~CAmbientEmitterVisitor() {}
};
struct CAmbientEmitterUpdateVisitor : CAmbientEmitterVisitor {
    virtual void Visit(CAmbientEmitter* emitter);
};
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
class CAmbientEmitter {
public:
    CAmbientZone* Zone;
    CAmbientDef* Definition;
    unsigned char Unrecovered08[0x78];
    CPKArray Cells;
    float GetVolume() const;
#ifdef FABLE_RETAIL_AMBIENT_ZONE_PASS32
    void Update();                                    // 00C44E80
#endif
};
class CPKVoiceHandle {
public:
    CGridListenerLink* GetContext(CAmbientEmitter* emitter);
    CSoundEventManager* GetEventManager(CAmbientEmitter* emitter);
};
class CAmbientEvent : public CPKVoiceHandle {
public:
    void* SoundDefinition;
    unsigned long DueTime;
    bool Random;
    long Handle;
    CAmbientEvent(void* definition, bool random);
    void Trigger(CAmbientEmitter* emitter);
};
FABLE_STATIC_ASSERT_AT(88,offsetof(CAmbientZone,DistanceRange)==0x44);
FABLE_STATIC_ASSERT_AT(89,offsetof(CAmbientZone,Cube)==0x4c);
FABLE_STATIC_ASSERT_AT(90,offsetof(CAmbientZone,GainScale)==0x160);
FABLE_STATIC_ASSERT_AT(91,offsetof(CAmbientEmitter,Cells)==0x80);
FABLE_STATIC_ASSERT_AT(92,sizeof(CAmbientEvent)==0x10);
#endif

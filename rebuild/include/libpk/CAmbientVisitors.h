#ifndef FABLE_LIBPK_CAMBIENTVISITORS_H
#define FABLE_LIBPK_CAMBIENTVISITORS_H
// The visitors that an ambient emitter and an ambient source send over their lists (NE3, 2026-12-22, kit NE3_VIS_A). DESCRIPTIVE libpk models (no PDB, no RTTI): each
// class is named after the member function that its slot 0 calls; the abstract bases keep the names of their landed deleting destructors.
//   vtable 0x012B7BAC  CVtable_012b7bac             slot 0 _purecall, slot 1 0x00C450D0
//   vtable 0x012B7BBC  CAmbientVoiceGainVisitor     slot 0 0x00C44C40, slot 1 0x00C450B0   sent by CAmbientEmitter::Finish 0x00C44E30
//   vtable 0x012B7E40  CVtable_012b7e40             slot 0 _purecall, slot 1 0x00C47540
//   vtable 0x012B7E48  CVtable_012b7e48             slot 0 _purecall, slot 1 0x00C47590
//   vtable 0x012B7E50  CAmbientChannelUpdateVisitor slot 0 0x00C46F60, slot 1 0x00C47520   sent by CAmbientSource::UpdateChannels 0x00C47210
//   vtable 0x012B7E58  CAmbientTriggerPlaceVisitor  slot 0 0x00C46F70, slot 1 0x00C47570   sent by CAmbientSource::UpdateTriggers 0x00C47260
//   vtable 0x012B7E60  CAmbientTriggerVolumeVisitor slot 0 0x00C46F80, slot 1 0x00C475C0   sent by CAmbientSource::Finish 0x00C472B0
class CPKVoiceHandle;
class CAmbientChannel;
class CAmbientTrigger;
class CAmbientEmitter;
class CAmbientSource;
struct CVtable_012b7bac {
    virtual void Visit(CPKVoiceHandle* handle) = 0;
    virtual ~CVtable_012b7bac() { }
};
struct CVtable_012b7e40 {
    virtual void Visit(CAmbientChannel* channel) = 0;
    virtual ~CVtable_012b7e40() { }
};
struct CVtable_012b7e48 {
    virtual void Visit(CAmbientTrigger* trigger) = 0;
    virtual ~CVtable_012b7e48() { }
};
struct CAmbientVoiceGainVisitor : public CVtable_012b7bac {      // 8 bytes
    CAmbientEmitter* m_pEmitter;                                 // +0x04
    CAmbientVoiceGainVisitor(CAmbientEmitter* emitter);          // 0x00C44DA0
    virtual void Visit(CPKVoiceHandle* handle);
};
struct CAmbientChannelUpdateVisitor : public CVtable_012b7e40 {  // 8 bytes
    CAmbientSource* m_pSource;                                   // +0x04
    CAmbientChannelUpdateVisitor(CAmbientSource* source);        // 0x00C46FF0
    virtual void Visit(CAmbientChannel* channel);
};
struct CAmbientTriggerPlaceVisitor : public CVtable_012b7e48 {   // 8 bytes
    CAmbientSource* m_pSource;                                   // +0x04
    CAmbientTriggerPlaceVisitor(CAmbientSource* source);         // 0x00C47010
    virtual void Visit(CAmbientTrigger* trigger);
};
struct CAmbientTriggerVolumeVisitor : public CVtable_012b7e48 {  // 8 bytes
    CAmbientSource* m_pSource;                                   // +0x04
    CAmbientTriggerVolumeVisitor(CAmbientSource* source);        // 0x00C47030
    virtual void Visit(CAmbientTrigger* trigger);
};
#endif // FABLE_LIBPK_CAMBIENTVISITORS_H

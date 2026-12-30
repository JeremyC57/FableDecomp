#ifndef FABLE_LIBPK_CRESOURCEVISITORS_H
#define FABLE_LIBPK_CRESOURCEVISITORS_H
// The five visitors that the resource registry hands to its lists, and their three abstract bases (GEN5, 2026-12-22, kit GEN_VIS_1).
// DESCRIPTIVE libpk model: this part of the image has no PDB and no RTTI. The visitor names are the landed ones of their Visit bodies (slot 0).
//   vtable 0x012B4150  CVtable_012b4150             slot 0 _purecall, slot 1 the deleting destructor 0x00C2AB70
//   vtable 0x012B4158  CVtable_012b4158             slot 0 _purecall, slot 1 0x00C2AC00
//   vtable 0x012B4160  CResourceWorldVisitor             slot 0 _purecall, slot 1 0x00C2AC50
//   vtable 0x012B4168  CSoundResourceResetVisitor   slot 0 0x00C2A450, slot 1 0x00C2AB50
//   vtable 0x012B4170  CSoundResourceUpdateVisitor  slot 0 0x00C2A460, slot 1 0x00C2ABB0
//   vtable 0x012B4178  CGridCursorUpdateVisitor     slot 0 0x00C2A470, slot 1 0x00C2ABE0
//   vtable 0x012B4180  CAllocateEmitterVisitor      slot 0 0x00C2A580, slot 1 0x00C2AC30
//   vtable 0x012B4188  CReleaseEmitterVisitor       slot 0 0x00C2A5A0, slot 1 0x00C2AC80
// Constructors: the bases' are written inline: with an implicit one, 0x00C2A620 (compiled under auto_inline(off)) would call it.
// Destructors: the bases' are inline and empty, the visitors' are implicit: their out-of-line copies store only the base vtable, and a unit built with
// /EHsc emits a deleting destructor that calls that copy (30 bytes), as retail has it.
struct CSoundResource;
struct CGridCursor;                                 // libpk/CGridCursor.h
struct CResourceWorld;
struct CAllocationKey;

#include "libpk/CResourceWorldVisitor.h"

struct CVtable_012b4150 {
    CVtable_012b4150() { }
    virtual void Visit(CSoundResource* resource) = 0;
    virtual ~CVtable_012b4150() { }
};
struct CVtable_012b4158 {
    CVtable_012b4158() { }
    virtual void Visit(CGridCursor* cursor) = 0;
    virtual ~CVtable_012b4158() { }
};
struct CSoundResourceResetVisitor : public CVtable_012b4150 {
    virtual void Visit(CSoundResource* resource);
};
struct CSoundResourceUpdateVisitor : public CVtable_012b4150 {
    virtual void Visit(CSoundResource* resource);
};
class CGridCursorUpdateVisitor : public CVtable_012b4158 {      // 8 bytes
public:
    CGridCursorUpdateVisitor(unsigned char flag);               // 0x00C2A620
    virtual void Visit(CGridCursor* cursor);
    unsigned char m_flag;                                       // +0x04
};
class CAllocateEmitterVisitor : public CResourceWorldVisitor {       // 8 bytes
public:
    CAllocateEmitterVisitor(CAllocationKey* owner);             // 0x00C2A690
    virtual void Visit(CResourceWorld* host);
    CAllocationKey* m_owner;                                    // +0x04
};
class CReleaseEmitterVisitor : public CResourceWorldVisitor {        // 8 bytes
public:
    CReleaseEmitterVisitor(CAllocationKey* owner);              // 0x00C2A6B0
    virtual void Visit(CResourceWorld* host);
    CAllocationKey* m_owner;                                    // +0x04
};

// The object that sends the first three (landed name CNavigatorSwitch, descriptive). Its two embedded lists take a visitor in virtual slot 10.
struct CNavigatorReceiver {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void Receive(CVtable_012b4158* visitor);            // slot 10 (+0x28)
};
struct CSoundResourceReceiver {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void Receive(CVtable_012b4150* visitor);            // slot 10 (+0x28)
};
struct CNavigatorSwitch {
    void*                  __vftable;       // +0x00
    unsigned char          m_state;         // +0x04
    unsigned char          _pad_0x05[3];
    CNavigatorReceiver     m_receiver;      // +0x08 (embedded; its members are not modelled)
    unsigned char          _pad_0x0c[0x2c];
    CSoundResourceReceiver m_soundResources; // +0x38 (embedded; its members are not modelled)
    void SendMessage012b4168();             // 0x00C2A700: sends a CSoundResourceResetVisitor
    void SendMessage012b4170();             // 0x00C2A750: sends a CSoundResourceUpdateVisitor
    void SendState(unsigned char unused);   // 0x00C2A7A0: sends a CGridCursorUpdateVisitor
#ifdef FABLE_RETAIL_CNAVIGATORSWITCH_SEND_ALL          // opt-in, declaration only (row 0x00C14DD0)
    void SendStateAndReset();               // 0x00C2A890: sends all three and clears m_state
#endif
};
#endif // FABLE_LIBPK_CRESOURCEVISITORS_H

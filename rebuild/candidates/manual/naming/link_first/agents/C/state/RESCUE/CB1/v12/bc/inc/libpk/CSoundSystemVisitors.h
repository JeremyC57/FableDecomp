#ifndef FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H
#define FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H
// The visitor that the sound system sends over its script hosts (NE3, 2026-12-22, kit NE3_VIS_B). DESCRIPTIVE libpk model (no PDB, no RTTI), named after the member
// function that its slot 0 calls; the abstract base keeps the name of its landed deleting destructor.
//   vtable 0x012B1AA8  CVtable_012b1aa8       slot 0 _purecall, slot 1 0x00C09B40
//   vtable 0x012B1B70  CPurgeOwnersVisitor    slot 0 0x00C088C0, slot 1 0x00C09B20   sent by CSoundSystem::PurgeUnreferencedOwners 0x00C091A0
#ifdef FABLE_RETAIL_BANK_CLASS                 // opt-in (kit C_BANK_CLASS_1): the bank by its one name; the old one goes with C_BANK_CLASS_2
class CStreamSoundBank; typedef CStreamSoundBank CScriptHost;
#else
class CScriptHost;
#endif
struct CVtable_012b1aa8 {
    virtual void Visit(CScriptHost* host) = 0;
    virtual ~CVtable_012b1aa8() { }
};
struct CPurgeOwnersVisitor : public CVtable_012b1aa8 {           // 4 bytes, vptr only
    CPurgeOwnersVisitor() { }
    virtual void Visit(CScriptHost* host);
};
#ifdef FABLE_RETAIL_CDRIVERVISITOR_CLASSES
// The visitor that a sound bank sends over its drivers (kit C_BANK_CLASS_1, 2026-12-23). DESCRIPTIVE like the others.
//   vtable 0x012B2238  CDriverVisitor         slot 0 _purecall, slot 1 0x00C0F010
//   vtable 0x012B2240  CFindDriverByIndex     slot 0 0x00C0EFE0, slot 1 0x00C0F4B0   sent by CStreamSoundBank::GetDriver 0x00C0EA70
struct CDriver;
struct CDriverVisitor {
    virtual void Visit(CDriver* driver) = 0;
    virtual ~CDriverVisitor() { }
};
struct CFindDriverByIndex : public CDriverVisitor {            // 0x10 bytes
    CFindDriverByIndex(unsigned long index) : m_count(0), m_index(index), m_pFound(0) { }
    virtual void Visit(CDriver* driver);
    virtual ~CFindDriverByIndex() { }                          // 0x00C0F000
    unsigned long m_count;                                     // +0x04 the drivers seen so far
    unsigned long m_index;                                     // +0x08
    CDriver* m_pFound;                                         // +0x0C
};
#endif
#endif // FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H

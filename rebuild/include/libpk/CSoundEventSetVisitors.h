#ifndef FABLE_LIBPK_CSOUNDEVENTSETVISITORS_H
#define FABLE_LIBPK_CSOUNDEVENTSETVISITORS_H
// The visitors that the event set sends over its pooled resources and its loading buffers (NE3, 2026-12-22, kit NE3_VIS_B). DESCRIPTIVE libpk models (no PDB, no RTTI):
// each class is named after what its slot 0 does; the abstract bases keep the names of their landed deleting destructors.
//   vtable 0x012B3804  CVtable_012b3804               slot 0 _purecall, slot 1 0x00C22E00
//   vtable 0x012B380C  CVtable_012b380c               slot 0 _purecall, slot 1 0x00C22E60
//   vtable 0x012B3840  CFindResourceByBankVisitor     slot 0 0x00C22D90, slot 1 0x00C242B0   sent by CSoundEventSet::FindWithBank 0x00C21F50
//   vtable 0x012B3848  CFindResourceByEmitterVisitor  slot 0 0x00C22DD0, slot 1 0x00C242D0   sent by CSoundEventSet::FindWithField24 0x00C21FA0 and FindWithField10 0x00C21FF0
//   vtable 0x012B3858  CReleaseBankBuffersVisitor     slot 0 0x00C21F00, slot 1 0x00C242F0   sent by CSoundEventSet::ReleaseBankBuffers 0x00C22260
class CPooledResource;
class CStreamSoundBank;
struct CStreamBuffer;
struct CVtable_012b3804 {
    virtual void Visit(CPooledResource* resource) = 0;
    virtual ~CVtable_012b3804() { }
};
struct CVtable_012b380c {
    virtual void Visit(CStreamBuffer* buffer) = 0;
    virtual ~CVtable_012b380c() { }
};
struct CFindResourceByBankVisitor : public CVtable_012b3804 {    // 0x0c bytes
    CPooledResource* m_pFound;                                   // +0x04
    CStreamSoundBank* m_pBank;                                   // +0x08
    CFindResourceByBankVisitor(CStreamSoundBank* bank) : m_pFound(0), m_pBank(bank) { }
    virtual void Visit(CPooledResource* resource);
};
struct CFindResourceByEmitterVisitor : public CVtable_012b3804 { // 0x0c bytes
    CPooledResource* m_pFound;                                   // +0x04
    unsigned int m_emitterId;                                    // +0x08
    CFindResourceByEmitterVisitor(unsigned int emitterId) : m_pFound(0), m_emitterId(emitterId) { }
    virtual void Visit(CPooledResource* resource);
};
struct CReleaseBankBuffersVisitor : public CVtable_012b380c {    // 8 bytes
    CStreamSoundBank* m_pBank;                                   // +0x04
    CReleaseBankBuffersVisitor(CStreamSoundBank* bank);          // 0x00C22240
    virtual void Visit(CStreamBuffer* buffer);
};
#endif // FABLE_LIBPK_CSOUNDEVENTSETVISITORS_H

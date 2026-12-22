#ifndef FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H
#define FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H
// The visitor that the sound system sends over its script hosts (NE3, 2026-12-22, kit NE3_VIS_B). DESCRIPTIVE libpk model (no PDB, no RTTI), named after the member
// function that its slot 0 calls; the abstract base keeps the name of its landed deleting destructor.
//   vtable 0x012B1AA8  CVtable_012b1aa8       slot 0 _purecall, slot 1 0x00C09B40
//   vtable 0x012B1B70  CPurgeOwnersVisitor    slot 0 0x00C088C0, slot 1 0x00C09B20   sent by CSoundSystem::PurgeUnreferencedOwners 0x00C091A0
class CScriptHost;
struct CVtable_012b1aa8 {
    virtual void Visit(CScriptHost* host) = 0;
    virtual ~CVtable_012b1aa8() { }
};
struct CPurgeOwnersVisitor : public CVtable_012b1aa8 {           // 4 bytes, vptr only
    CPurgeOwnersVisitor() { }
    virtual void Visit(CScriptHost* host);
};
#endif // FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H

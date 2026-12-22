#ifndef FABLE_LIBPK_CALLOCATEVISITOR_H
#define FABLE_LIBPK_CALLOCATEVISITOR_H
// The visitor that CResourceWorld::AllocateForAll 0x00C362F0 sends over the owner set (NE3, 2026-12-22, kit NE3_VIS_B). DESCRIPTIVE libpk model (no PDB, no RTTI); the
// class is the landed one of the constructor 0x00C36270, and the abstract base keeps the name of its landed deleting destructor.
//   vtable 0x012B465C  CVtable_012b465c   slot 0 _purecall, slot 1 0x00C2CD70
//   vtable 0x012B50CC  CAllocateVisitor   slot 0 0x00C36260, slot 1 0x00C366A0
struct CResourceWorld;
struct CVtable_012b465c {
    virtual void Visit(void* owner) = 0;
    virtual ~CVtable_012b465c() { }
};
struct CAllocateVisitor : public CVtable_012b465c {              // 8 bytes
    CResourceWorld* m_pWorld;                                    // +0x04
    CAllocateVisitor(CResourceWorld* world);                     // 0x00C36270
    virtual void Visit(void* owner);
};
#endif // FABLE_LIBPK_CALLOCATEVISITOR_H

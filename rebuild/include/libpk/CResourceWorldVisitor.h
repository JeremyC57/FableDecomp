// CResourceWorldVisitor -- the abstract visitor that libpk's lists of CResourceWorld pass to each item (virtual slot 10 of the list). Table 0x012B4160: slot 0 _purecall, slot 1 the deleting destructor 0x00C2AC50.
// Identity (descriptive; libpk has no PDB or RTTI): the item type of the landed Visit functions of the derived tables 0x012B4180 (0x00C2A580) and 0x012B4188 (0x00C2A5A0). Four more tables derive
//   from it: 0x012B51C8, 0x012B51D8, 0x012B51E0 and 0x012B51E8, the visitors of libpk/CGridCursor.h and libpk/CGridCursorOwners.h.
#ifndef FABLE_LIBPK_CRESOURCEWORLDVISITOR_H
#define FABLE_LIBPK_CRESOURCEWORLDVISITOR_H

struct CResourceWorld;

struct CResourceWorldVisitor {
    CResourceWorldVisitor() { }
    virtual void Visit(CResourceWorld* world) = 0;
    virtual ~CResourceWorldVisitor() { }
};

#endif

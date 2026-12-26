#ifndef FABLE_LIBPK_CATMOSVISITORS_H
#define FABLE_LIBPK_CATMOSVISITORS_H
// The visitors that the atmosphere system (0x00C14D80) and an atmosphere (0x00C2CB80) send over their lists each frame.
// Descriptive names (libpk has no PDB or RTTI); each class is told by the table its constructor stores.
// Destructors: the two derived ones are empty and stand in the file of the function that builds the visitor, that of CAtmosVisitor is inline. The out-of-line copies store only the table of the base.
#include "libpk/CAllocateVisitor.h"                        // CVtable_012b465c

class CSoundAtmos;                                         // libpk/CSoundAtmos.h
struct CAtmosVisitor {                                  // table 0x012B2834
    CAtmosVisitor() { }                                          // written inline: with the implicit one the units that keep the constructor of the visitor out of line call it
    virtual void Visit(CSoundAtmos* atmos) = 0;
    virtual ~CAtmosVisitor() { }
};
struct CAtmosUpdateVisitor : public CAtmosVisitor {           // table 0x012B283C
    virtual void Visit(CSoundAtmos* atmos);                         // 0x00C14D70
    virtual ~CAtmosUpdateVisitor();                                 // 0x00C15100
};
struct CAtmosChannelUpdateVisitor : public CVtable_012b465c {    // table 0x012B4664
    virtual void Visit(void* channel);                              // 0x00C2C740
    virtual ~CAtmosChannelUpdateVisitor();                          // 0x00C2CD40
};

#endif // FABLE_LIBPK_CATMOSVISITORS_H

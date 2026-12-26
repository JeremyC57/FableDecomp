#ifndef FABLE_LIBPK_CGRIDCURSORVISITORS_H
#define FABLE_LIBPK_CGRIDCURSORVISITORS_H
// The visitors that a grid cursor sends over its resource entries (0x00C36E00, 0x00C36DB0, 0x00C36E50).
// Descriptive names (libpk has no PDB or RTTI); each class is told by the table its constructor stores.
// Destructors: empty; each one stores only the table of the base. Each is defined once, in the file of the function that builds the visitor, which also writes the deleting destructor.
#include "libpk/CResourceWorldVisitor.h"

struct CVector3;
struct CGridRestartVisitor : public CResourceWorldVisitor {           // table 0x012B51C8
    virtual void Visit(CResourceWorld* world);                      // 0x00C36C80
    virtual ~CGridRestartVisitor();                            // 0x00C37360
};
struct CGridBeginVisitor : public CResourceWorldVisitor {             // table 0x012B51D0
    CVector3* Origin;                                        // +0x04
    CGridBeginVisitor(CVector3* origin);         // 0x00C36D60
    virtual void Visit(CResourceWorld* world);                      // 0x00C36C90
    virtual ~CGridBeginVisitor();                            // 0x00C37390
};
struct CGridEndVisitor : public CResourceWorldVisitor {               // table 0x012B51D8
    virtual void Visit(CResourceWorld* world);                      // 0x00C36CA0
    virtual ~CGridEndVisitor();                            // 0x00C373D0
};

#endif // FABLE_LIBPK_CGRIDCURSORVISITORS_H

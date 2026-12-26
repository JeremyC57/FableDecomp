#ifndef FABLE_LIBPK_CAMBIENTEMITTERVISITORS_H
#define FABLE_LIBPK_CAMBIENTEMITTERVISITORS_H
// The visitors that a resource entry sends over its emitters (0x00C363E0, 0x00C36340, 0x00C36390).
// Descriptive names (libpk has no PDB or RTTI); each class is told by the table its constructor stores.
// Destructors: empty; each one stores only the table of the base. One with an address is defined in the file of the function that builds the visitor, which also writes the deleting destructor.

class CAmbientEmitter;
struct CAmbientEmitterVisitor {                            // table 0x012B50C4
    CAmbientEmitterVisitor() { }                                          // written inline: with the implicit one the units that keep the constructor of the visitor out of line call it
    virtual void Visit(CAmbientEmitter* emitter) = 0;
    virtual ~CAmbientEmitterVisitor() { }
};
struct CAmbientEmitterUpdateVisitor : public CAmbientEmitterVisitor {  // table 0x012B50D4
    virtual void Visit(CAmbientEmitter* emitter);                   // 0x00C36230
    virtual ~CAmbientEmitterUpdateVisitor();        // 0x00C366D0
};
struct CEmitterClearCellsVisitor : public CAmbientEmitterVisitor {     // table 0x012B50DC
    virtual void Visit(CAmbientEmitter* emitter);                   // 0x00C36240
#ifdef FABLE_RETAIL_EMITTER_CLEARCELLS_DTOR_DECL   // opt-in (kit C_PKTABLES_5): declared, for the one file that defines it
    virtual ~CEmitterClearCellsVisitor();          // 0x00C36730
#else
    virtual ~CEmitterClearCellsVisitor() { }
#endif
};
struct CEmitterAddCellVisitor : public CAmbientEmitterVisitor {        // table 0x012B50E4
    unsigned long Index;                                     // +0x04
    CEmitterAddCellVisitor(void* index);        // 0x00C362D0
    virtual void Visit(CAmbientEmitter* emitter);                   // 0x00C36250
    virtual ~CEmitterAddCellVisitor();              // 0x00C36760
};

#endif // FABLE_LIBPK_CAMBIENTEMITTERVISITORS_H

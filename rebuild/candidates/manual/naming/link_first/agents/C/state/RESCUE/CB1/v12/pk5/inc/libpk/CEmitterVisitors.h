#ifndef FABLE_LIBPK_CEMITTERVISITORS_H
#define FABLE_LIBPK_CEMITTERVISITORS_H
// The visitors that the instance registry sends over its emitters (0x00C2BCF0, 0x00C2BD40, 0x00C2BCA0), and the one an emitter sends over its ambient sources (0x00C37BF0).
// Descriptive names (libpk has no PDB or RTTI); each class is told by the table its constructor stores.
// Destructors: empty; each one stores only the table of the base. One with an address is defined in the file of the function that builds the visitor, which also writes the deleting destructor.

class CAmbientSource;
struct SEmitterSourceItem;
struct CEmitterVisitor {                                  // table 0x012B44A8
    CEmitterVisitor() { }                                          // written inline: with the implicit one the units that keep the constructor of the visitor out of line call it
    virtual void Invoke(void* emitter) = 0;
    virtual ~CEmitterVisitor() { }
};
struct CEmitterDeactivateVisitor : public CEmitterVisitor {     // table 0x012B44B0
    virtual void Invoke(void* emitter);                             // 0x00C2BAA0
#ifdef FABLE_RETAIL_EMITTER_DEACTIVATE_DTOR_DECL   // opt-in (kit C_PKTABLES_5): declared, for the one file that defines it
    virtual ~CEmitterDeactivateVisitor();          // 0x00C2BEE0
#else
    virtual ~CEmitterDeactivateVisitor() { }
#endif
};
struct CEmitterCreateEntryVisitor : public CEmitterVisitor {    // table 0x012B44B8
    SEmitterSourceItem* m_pItem;                             // +0x04
    CEmitterCreateEntryVisitor(void* item);     // 0x00C2BC60
    virtual void Invoke(void* emitter);                             // 0x00C2BAB0
    virtual ~CEmitterCreateEntryVisitor();          // 0x00C2BF30
};
struct CEmitterDestroyEntryVisitor : public CEmitterVisitor {   // table 0x012B44C0
    SEmitterSourceItem* m_pItem;                             // +0x04
    CEmitterDestroyEntryVisitor(void* item);    // 0x00C2BC80
    virtual void Invoke(void* emitter);                             // 0x00C2BAD0
    virtual ~CEmitterDestroyEntryVisitor();         // 0x00C2BF60
};
struct CAmbientSourceVisitor {                                  // table 0x012B527C
    CAmbientSourceVisitor() { }                                          // written inline: with the implicit one the units that keep the constructor of the visitor out of line call it
    virtual void Visit(CAmbientSource* source) = 0;
    virtual ~CAmbientSourceVisitor() { }
};
struct CAmbientSourceUpdateVisitor : public CAmbientSourceVisitor {   // table 0x012B5284
    virtual void Visit(CAmbientSource* source);                     // 0x00C37970
    virtual ~CAmbientSourceUpdateVisitor();         // 0x00C37EC0
};

#endif // FABLE_LIBPK_CEMITTERVISITORS_H

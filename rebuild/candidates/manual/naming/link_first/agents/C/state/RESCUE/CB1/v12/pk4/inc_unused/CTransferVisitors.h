#ifndef FABLE_LIBPK_CTRANSFERVISITORS_H
#define FABLE_LIBPK_CTRANSFERVISITORS_H
// The three visitors that write the records of a bank. Each has a base of its own.
// Descriptive names (libpk has no PDB or RTTI); each class is told by the table its constructor stores.
// Destructors: written out, inline and empty. The out-of-line copies store only the table of the base; the units that build a visitor emit them with the deleting destructor.

class PKSerialiseCParser;
struct SSampleHeader;
struct SDriverRecord;
struct CEventRecord;
class CVtable_012b4964 {                                  // table 0x012B4964
public:
    CVtable_012b4964() { }                                          // written inline: with the implicit one the units that keep the constructor of the visitor out of line call it
    virtual void Visit(SSampleHeader* record) = 0;
    virtual ~CVtable_012b4964() { }
};
class CUnprovenTransferVisitor_00C2ED90 : public CVtable_012b4964 { // table 0x012B497C
public:
    CUnprovenTransferVisitor_00C2ED90(PKSerialiseCParser* archive); // 0x00C2EE20
    virtual void Visit(SSampleHeader* record);                      // 0x00C2ED90
    virtual ~CUnprovenTransferVisitor_00C2ED90() { }
    PKSerialiseCParser* Archive;                                // +0x04
    unsigned long Failures;                                     // +0x08
};
class CVtable_012b496c {                                  // table 0x012B496C
public:
    CVtable_012b496c() { }                                          // written inline: with the implicit one the units that keep the constructor of the visitor out of line call it
    virtual void Visit(SDriverRecord* record) = 0;
    virtual ~CVtable_012b496c() { }
};
class CUnprovenTransferVisitor_00C2EDC0 : public CVtable_012b496c { // table 0x012B4984
public:
    CUnprovenTransferVisitor_00C2EDC0(PKSerialiseCParser* archive); // 0x00C2EE40
    virtual void Visit(SDriverRecord* record);                      // 0x00C2EDC0
    virtual ~CUnprovenTransferVisitor_00C2EDC0() { }
    PKSerialiseCParser* Archive;                                // +0x04
    unsigned long Failures;                                     // +0x08
};
class CVtable_012b4974 {                                  // table 0x012B4974
public:
    CVtable_012b4974() { }                                          // written inline: with the implicit one the units that keep the constructor of the visitor out of line call it
    virtual void Visit(CEventRecord* record) = 0;
    virtual ~CVtable_012b4974() { }
};
class CUnprovenTransferVisitor_00C2EDF0 : public CVtable_012b4974 { // table 0x012B498C
public:
    CUnprovenTransferVisitor_00C2EDF0(PKSerialiseCParser* archive); // 0x00C2EE60
    virtual void Visit(CEventRecord* record);                       // 0x00C2EDF0
    virtual ~CUnprovenTransferVisitor_00C2EDF0() { }
    PKSerialiseCParser* Archive;                                // +0x04
    unsigned long Failures;                                     // +0x08
};

#endif // FABLE_LIBPK_CTRANSFERVISITORS_H

#ifndef FABLE_LIBPK_CBANKRECORDVISITORS_H
#define FABLE_LIBPK_CBANKRECORDVISITORS_H
// The three visitors with which a bank's record lists write their records through a PKSerialiseCParser, each with an abstract base of its own.
// Descriptive names (libpk has no PDB and no RTTI); each class is told by the class table that its constructor or its destructor stores.
// Class tables have two slots: Visit, the deleting destructor. The destructors of the writers are defined in the file of the Transfer that builds the visitor.
struct PKSerialiseCParser;
struct SSampleHeader;
struct SDriverRecord;
struct CEventRecord;

class CSampleHeaderVisitor {                            // table 0x012B4964: 0 pure, 1 the deleting destructor 0x00C2F440
public:
    CSampleHeaderVisitor() { }
    virtual void Visit(SSampleHeader* record) = 0;
    virtual ~CSampleHeaderVisitor() { }
};
class CSampleHeaderWriter : public CSampleHeaderVisitor {     // table 0x012B497C
public:
    CSampleHeaderWriter(PKSerialiseCParser* archive);   // 0x00C2EE20
    virtual void Visit(SSampleHeader* record);       // 0x00C2ED90
    virtual ~CSampleHeaderWriter();                     // 0x00C2F3B0
    PKSerialiseCParser* Archive;                  // +0x04
    unsigned long Failures;                       // +0x08
};

class CDriverRecordVisitor {                            // table 0x012B496C: 0 pure, 1 the deleting destructor 0x00C2F460
public:
    CDriverRecordVisitor() { }
    virtual void Visit(SDriverRecord* record) = 0;
    virtual ~CDriverRecordVisitor() { }
};
class CDriverRecordWriter : public CDriverRecordVisitor {     // table 0x012B4984
public:
    CDriverRecordWriter(PKSerialiseCParser* archive);   // 0x00C2EE40
    virtual void Visit(SDriverRecord* record);       // 0x00C2EDC0
    virtual ~CDriverRecordWriter();                     // 0x00C2F3E0
    PKSerialiseCParser* Archive;                  // +0x04
    unsigned long Failures;                       // +0x08
};

class CEventRecordVisitor {                            // table 0x012B4974: 0 pure, 1 the deleting destructor 0x00C2F480
public:
    CEventRecordVisitor() { }
    virtual void Visit(CEventRecord* record) = 0;
    virtual ~CEventRecordVisitor() { }
};
class CEventRecordWriter : public CEventRecordVisitor {     // table 0x012B498C
public:
    CEventRecordWriter(PKSerialiseCParser* archive);   // 0x00C2EE60
    virtual void Visit(CEventRecord* record);       // 0x00C2EDF0
    virtual ~CEventRecordWriter();                     // 0x00C2F410
    PKSerialiseCParser* Archive;                  // +0x04
    unsigned long Failures;                       // +0x08
};
#endif

#ifndef FABLE_LIBPK_CLOADLOGVISITOR_H
#define FABLE_LIBPK_CLOADLOGVISITOR_H
// The visitor that CLoadLog::SetSourceName 0x00C308A0 sends over the messages of the log (NE3, 2026-12-22, kit NE3_VIS_B). DESCRIPTIVE libpk model (no PDB, no RTTI);
// its slot 0 is empty in retail. The abstract base keeps the name of its landed deleting destructor.
//   vtable 0x012B4C20  CVtable_012b4c20        slot 0 _purecall, slot 1 0x00C30A70
//   vtable 0x012B4C28  CLoadMessageVisitor     slot 0 0x00C307D0, slot 1 0x00C30A50
struct CLoadMessage;
struct CVtable_012b4c20 {
    virtual void Visit(CLoadMessage* message) = 0;
    virtual ~CVtable_012b4c20() { }
};
struct CLoadMessageVisitor : public CVtable_012b4c20 {           // 4 bytes, vptr only
    CLoadMessageVisitor() { }
    virtual void Visit(CLoadMessage* message);
};
#endif // FABLE_LIBPK_CLOADLOGVISITOR_H

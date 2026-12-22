// CGridCursorUpdateVisitor::~CGridCursorUpdateVisitor() -- empty virtual destructor: only the base vtable store is left
// Leaf: ??1CGridCursorUpdateVisitor@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2ABD0, 7 bytes, thiscall, plain `ret`.
// Identity: CNavigatorSwitch::SendState 0x00C2A7A0 builds the visitor on its stack and lets it die there; the EH unwind funclet 0x01213599, its only caller besides the deleting
//   destructor, destroys it. The own vtable is 0x012B4178 (slot 0 0x00C2A470, landed as CGridCursorUpdateVisitor::Visit).
//   libpk has no PDB or RTTI; the class name is descriptive (landed on the same table).
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B4158 is left.
// Naming (GEN5, 2026-12-22, hand kit 3): the self was the stand-in ??1T@@QAE@XZ.
struct CGridCursor;                             // libpk/CGridCursor.h

struct CVtable_012b4158 {                       // the visitor base, vtable 0x012B4158
    virtual void Visit(CGridCursor* cursor) = 0;   // slot 0
    virtual ~CVtable_012b4158() { }             // slot 1
};

class CGridCursorUpdateVisitor : public CVtable_012b4158 {   // vtable 0x012B4178, 8 bytes
public:
    virtual void Visit(CGridCursor* cursor);    // slot 0: 0x00C2A470
    virtual ~CGridCursorUpdateVisitor() { }     // slot 1
    unsigned char m_flag;                       // +0x04
};

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the destructor as the pick-any copy that the unit of 0x00C2A7A0 emits too. File-local; never called.
void EmitVisitorDestructor(CGridCursorUpdateVisitor* visitor)
{
    visitor->CGridCursorUpdateVisitor::~CGridCursorUpdateVisitor();
}
}


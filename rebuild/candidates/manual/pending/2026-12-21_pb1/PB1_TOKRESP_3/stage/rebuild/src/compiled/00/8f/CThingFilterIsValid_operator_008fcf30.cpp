// Non-virtual member whose entire body calls one of its own virtuals; VC7.1
// Leaf: ?Process@CAIStateGroupBase@@QAEXXZ
// Name fix (PB1, kit PB1_TOKRESP_3): self respelt by token rename from the shared stand-in ?Run@T@@QAEXXZ to
//   ?Process@CAIStateGroupBase@@QAEXXZ, the spelling the landed caller 0x0088B7A0 already binds here (descriptive, one source: caller
//   binding; no PDB, map or header name). Rename-only: the object is bit-identical apart from the symbol name.
// tail-jumps through the vtable (slot 12). __fastcall this=ecx.
struct CAIStateGroupBase {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void Target();
    void Process();
};
void CAIStateGroupBase::Process() { this->Target(); }
// CCarrySlotDef::CCarrySlotDef() -- the CSubDefClassBase base, this def's vtable, and its CDefString members unset (TablePos -1)
// Leaf: ??0CCarrySlotDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C1DC, 26 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x01231F04 (RTTI .?AVCCarrySlotDef@@ : CSubDefClassBase : CDefClassBase : ...); FableWin.pdb / Ego_r.pdb
//   ??0CCarrySlotDef@@QAE@XZ; the -1 stores sit on the class's CDefString members (Ego_r.pdb layout, retail = Ego_r.pdb).
// Callees: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0.
// Shape (family K089, representative 0x0044C1DC): the implicit-style default constructor in a size TU: the base call, the
//   vtable store, each CDefString's inline `TablePos(-1)` as `or dword ptr [m],-1`; the POD members stay uninitialised.
// CDefString is defined above the size pragma: VC7.1 compiles an inline function's out-of-line COMDAT under the optimize setting in force
//   where it is defined, so the default constructor's copy is retail's 9-byte ??0CDefString (0x0042D9D0), not a size-form variant.
class CDefString {                                       // 4 bytes, an index into the def string table
public:
    long TablePos;
    CDefString() : TablePos(-1) { }
};
#pragma optimize("s", on)
class CSubDefClassBase {                                            // retail 0x28 bytes (members not touched here)
public:
    CSubDefClassBase();                                             // 0x0044C0C0
    virtual ~CSubDefClassBase();
    unsigned char _body[0x28 - 4];
};
class CCarrySlotDef : public CSubDefClassBase {
public:
    CCarrySlotDef();
    CDefString DummyPosName;                            // +0x28
    long       DummyPosIndex;                           // +0x2C
    bool       PrimarySlot;                             // +0x30
    CDefString SecondaryDummyPosName;                   // +0x34
};
CCarrySlotDef::CCarrySlotDef()
{
}
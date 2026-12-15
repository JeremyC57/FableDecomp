// CLipSyncDataBank::NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>& counts) -- resize the entry vector at +0x164 to the bank's size, new entries zero-filled (an 8-byte zero temporary built on the stack; `resize(size, value)` @ 0x00A43F20)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A42E70, length 48 bytes.
// Leaf: ?NotifyBankSize@CLipSyncDataBank@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CLipSyncDataBank); the local model
//   declares it protected virtual, taking the PDB `const CArray<CBankFileDataTypeCount>&` (forward-declared; the body does not read it), with the vptr word taking the first 4 bytes of the old leading pad (same layout).
// Callees: 0x00A43F20 (vector resize, thiscall on the vector at +0x164). Shape: an 8-byte frame for the zero value, stores scheduled after the pushes, `ret 8`.
struct SEntry_00a42e70 {                           // two floats, zeroed by the inline constructor (immediate stores, scheduled after the pushes)
    float m_0;
    float m_4;
    SEntry_00a42e70() : m_0(0.0f), m_4(0.0f) { }
};
struct CRetailVector_00a42e70 {
    SEntry_00a42e70* m_first;
    SEntry_00a42e70* m_last;
    SEntry_00a42e70* m_end;
    void resize(unsigned long size, const SEntry_00a42e70& value);   // 0x00A43F20
};
template <class T> class CArray;                  // engine/CArray.h (forward declaration only)
class CBankFileDataTypeCount;

class CLipSyncDataBank { public:
    unsigned char         _pad00[0x160];
    CRetailVector_00a42e70 m_entries;              // +0x164
protected:
    virtual void NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>& counts);
};

void CLipSyncDataBank::NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>& counts)
{
    m_entries.resize(size, SEntry_00a42e70());
}
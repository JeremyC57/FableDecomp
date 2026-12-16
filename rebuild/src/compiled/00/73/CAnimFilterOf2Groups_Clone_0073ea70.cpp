// Leaf: ?Clone@CAnimFilterOf2Groups@@UBEPAVCAnimFilterBase@@XZ
// CAnimFilterOf2Groups::Clone() -- virtual: heap-copies the filter via the two-group constructor.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073EA70, length 67 bytes.
// Callees: operator new 0x00BFEA1A, CCharString::CCharString() 0x0099E4B0 (twice, Group1 and Group2),
//          CAnimFilterOf2Groups::SetGroups(const CCharString&, const CCharString&) 0x0073E040.
// Shape: `new` null-checked by the compiler; the constructor is inline (vtable 0x01267578 stored, the two
// CCharString members default-constructed) and its body calls the out-of-line SetGroups, which assigns the
// strings and recomputes the CRCs -- that is why the vtable store and the member constructors sit in Clone.
// CAnimFilterOf3Groups / CAnimFilterOfGroup keep their constructors out of line instead (0x0073E2F0, 0x0073E9A0).
class CCharString { public:
    void* PStringData;
    CCharString();                                       // 0x0099E4B0
};

class CAnimFilterBase;                                   // the PDB base (Clone's covariant return is spelt with it)
struct CAnimFilterOf2Groups {
    virtual long Accepts(const void* anim);
    virtual CAnimFilterBase* Clone() const;
    CCharString Group1;                                  // +4
    CCharString Group2;                                  // +8
    unsigned long Group1CRC;                             // +0xc
    unsigned long Group2CRC;                             // +0x10
    CAnimFilterOf2Groups(const CCharString& group1, const CCharString& group2) { SetCurrentGroupNames(group1, group2); }
    void SetCurrentGroupNames(const CCharString& group1, const CCharString& group2);   // 0x0073E040 (FableWin; NF292, was SetGroups)
};

// Naming (N3 S1_LV2): Ego_r + FableWin ?Clone@CAnimFilterOf2Groups@@UBEPAVCAnimFilterBase@@XZ (const, the base-typed return of the virtual); the
// copy is handed back as its base view (offset 0).
CAnimFilterBase* CAnimFilterOf2Groups::Clone() const
{
    return (CAnimFilterBase*)new CAnimFilterOf2Groups(Group1, Group2);
}
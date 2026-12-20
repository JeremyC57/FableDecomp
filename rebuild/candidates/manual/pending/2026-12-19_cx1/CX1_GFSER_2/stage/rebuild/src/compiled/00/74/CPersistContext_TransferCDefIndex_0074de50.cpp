// CPersistContext::TransferVector<CDefIndex>(const char* name, std::vector<CDefIndex>& value) -- persist one vector member ("CreatureFamilies"): CRC-check the key, then by mode text load / text save / binary load / binary save / reset to empty
// Leaf: ??$TransferVector@VCDefIndex@@@CPersistContext@@QAEXPBDAAV?$vector@VCDefIndex@@V?$allocator@VCDefIndex@@@std@@@std@@@Z
// Name: Ego_r.pdb (0x00503804) + FableWin.pdb (0x01BF733B) ??$TransferVector@VCDefIndex@@@CPersistContext@@...; the only TransferVector<CDefIndex> in
//   either set, and the binder CTCCreatureGenerator::OnSerialise 0x0074B900 passes its CArray<CDefIndex> (a std::vector<CDefIndex>) here.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074DE50 (the switch table follows the code), `ret 8`. Called from CTCCreatureGenerator serialise (0x0074B900) with the key "CreatureFamilies".
// Callees: CPersistContext::CheckCRC 0x00404500, CPersistContext::TransferVectorLoadText 0x009BB110 and TransferVectorSaveText
//   0x009BAC80 (both take the CPersistContext_TransferableVector<T> wrapper, vtable 0x01268AF0), GFSerialiseVectorBinaryIn<T>
//   0x004E89F7 and GFSerialiseVectorBinaryOut<T> 0x004E89C5 (both `__fastcall` stream, vector), and for the reset mode
//   `value.clear()`, emitted out of line in this module (0x0074D5D0).
// Shape: the persist mode (CPersistContext +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset) is a
//   closed enum, so the switch ends in `default: __assume(0)` and VC7.1 emits the bare `jmp [eax*4+table]` with no range
//   check; VC7.1 lays the case bodies out in source order, and retail has them 4,3,2,1,0, so the source lists them in that
//   order. The 8-byte frame is the {vtable, vector*} wrapper shared by the two text arms; the key stays in edi from the
//   CheckCRC push. CPersistContext layout from Ego_r.pdb (0x2C bytes): UseDefaults +0x14, Mode +0x18, PLoadStream +0x24,
//   PSaveStream +0x28. The element type comes from the PDB member that owns the key where one exists.
class CDataOutputStream;
class CMemoryDataInputStream;
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefIndex.h"
template <> void std::vector<CDefIndex, std::allocator<CDefIndex> >::clear();   // 0x0074D5D0: out of line in this module (declared, not defined)

template <class T> void __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, std::vector<T, std::allocator<T> >& value);   // 0x004E89F7 for T = CDefIndex
template <> void __fastcall GFSerialiseVectorBinaryIn<CDefIndex>(CMemoryDataInputStream& stream, std::vector<CDefIndex, std::allocator<CDefIndex> >& value);
template <class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value);       // 0x004E89C5 for T = CDefIndex
template <> void __fastcall GFSerialiseVectorBinaryOut<CDefIndex>(CDataOutputStream& stream, std::vector<CDefIndex, std::allocator<CDefIndex> >& value);

class CPersistContext_TransferableVectorGenericType { public:
    virtual long GetCount();
};
template <class T> struct CPersistContext_TransferableVector : CPersistContext_TransferableVectorGenericType {   // vtable 0x01268AF0
    std::vector<T>* TransVector;
    CPersistContext_TransferableVector(std::vector<T>& v) : TransVector(&v) {}
    virtual long GetCount();
};

class CPersistContext { public:
    unsigned char           _pad00[0x14];
    bool                    UseDefaults;          // +0x14
    unsigned char           _pad15[3];
    long                    Mode;                 // +0x18
    unsigned char           _pad1c[8];
    CMemoryDataInputStream* PLoadStream;           // +0x24
    CDataOutputStream*      PSaveStream;           // +0x28
    protected: void CheckCRC(const char* name); public:              protected: // 0x00404500
    void TransferVectorSaveText(const char* name, CPersistContext_TransferableVectorGenericType& item); public:   protected: // 0x009BAC80
    void TransferVectorLoadText(const char* name, CPersistContext_TransferableVectorGenericType& item); public:   // 0x009BB110
    template <class T> void TransferVector(const char* name, std::vector<T>& value);
};

template <class T>
void CPersistContext::TransferVector(const char* name, std::vector<T>& value)
{
    CheckCRC(name);
    switch (Mode) {
    case 4:
        value.clear();
        break;
    case 3:
        GFSerialiseVectorBinaryOut<T>(*PSaveStream, value);
        break;
    case 2:
        GFSerialiseVectorBinaryIn<T>(*PLoadStream, value);
        break;
    case 1: {
        CPersistContext_TransferableVector<T> item(value);
        TransferVectorSaveText(name, item);
        break;
    }
    case 0: {
        CPersistContext_TransferableVector<T> item(value);
        TransferVectorLoadText(name, item);
        break;
    }
    default:
        __assume(0);
    }
}

template void CPersistContext::TransferVector<CDefIndex>(const char* name, std::vector<CDefIndex>& value);
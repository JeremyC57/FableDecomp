// CDataBank::ConvertNarratorNameToIndex(const CCharString& name) -- index of `name` in the bank's Narrators array, or -1
// Leaf: ?ConvertNarratorNameToIndex@CDataBank@NGameText@@QBEJABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C7EF0, length 120 bytes.
// Callees: Compare(const char*, const char*) @ 0x00411570 (`__fastcall`), reached through the inlined CCharString equality
// (same data block, both blocks present with equal lengths, then Compare == 0 as `neg ; sbb al,al ; inc al`).
// Layout: Narrators is the CArray<CCharString> at retail +0x204 (Ego_r.pdb +0x284; retail CArray is 0x0c bytes:
// first/last/end) -- modelled locally.
// Shape: a plain index loop against Size() (`(last - first) >> 2`, unsigned compare, re-read every iteration). With
// Compare's body visible (FABLE_RETAIL_CBASICSTRING_COMPARE_BODY) VC7.1 knows the call writes no memory, so it rotates the
// loop, walks the elements with a cursor (ebx, `add ebx,4`) and reads the key's data block once after the entry test.
#include "fable_compiler.h"
// LF8 (link-first, Compare_00411570 family E): the local CCharStringData / CCharString model and the made-up declaration
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the inlined
//   CCharString::operator== calls ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body
//   stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY as a pick-any copy identical to the home (with it VC7.1 knows the
//   call writes no memory and keeps the key's data block in a register across the calls, as retail does).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"
struct CCharStringArray {                          // CArray<CCharString>: first/last/end
    CCharString* m_pFirst;
    CCharString* m_pLast;
    CCharString* m_pEnd;
    unsigned long Size() const { return m_pLast - m_pFirst; }
    const CCharString& operator[](unsigned long i) const { return m_pFirst[i]; }
};

// NF502 scope route: CDataBank lives in NGameText (the PDB spelling's scope)
namespace NGameText { 
struct CDataBank {
    unsigned char    _pad00[0x204];
    CCharStringArray Narrators;                    // +0x204
    long ConvertNarratorNameToIndex(const CCharString& name) const;
};
}
using NGameText::CDataBank;


long NGameText::CDataBank::ConvertNarratorNameToIndex(const CCharString& name) const
{
    for (unsigned long i = 0; i < Narrators.Size(); ++i) {
        if (Narrators[i] == name)
            return i;
    }
    return -1;
}
// Naming (NF502 scope route, R499-5): CDataBank moved into NGameText from the PDB spelling (was ?ConvertNarratorNameToIndex@CDataBank@@QBEJABVCCharString@@@Z), in self_symbols.tsv until C_NAMES2_5; body unchanged

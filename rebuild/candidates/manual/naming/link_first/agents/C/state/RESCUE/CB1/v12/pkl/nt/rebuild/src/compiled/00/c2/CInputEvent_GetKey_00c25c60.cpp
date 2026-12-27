// CSampleRef::GetSample() const -- the sample the reference holds (its first word)
// Leaf: ?GetSample@CSampleRef@@QBEPAUCSample@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C25C60 (mov eax,[ecx] ; ret).
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?GetIntMember_00c25c60@T@@QAEHXZ. Descriptive: libpk has no PDB or RTTI. The comparators of two
//   references, 0x00C25CE0 and 0x00C25D50, call it on the reference and read the word at +4 of the result as the number of the sample.
// Unit (Option S): the file holds the three functions of the class that stand together in Fable.exe, in address order: GetSample 0x00C25C60, operator== 0x00C25CE0
//   and operator< 0x00C25D50. The two operators call GetSample out of line and keep edx across the calls, so the compiler knew its body: one file.
#define FABLE_RETAIL_CSAMPLEREF_GETSAMPLE
#include "libpk/CSampleRef.h"

struct CSample {
    void* m_vtable;                                  // +0x00
    unsigned long m_id;                              // +0x04
};

#pragma auto_inline(off)                             // Fable.exe calls GetSample from both operators
CSample* CSampleRef::GetSample() const
{
    return reinterpret_cast<CSample*>(Sample);
}

// Key1 is the bank, Key2 the index of the sample in it, Key3 the kind.
bool __fastcall operator==(const CSampleRef& a, const CSampleRef& b)
{
    if (a.Key3 != b.Key3)
        return false;
    if (a.Key2 != b.Key2)
        return false;
    if ((unsigned long)a.Key2 < 0x8000 && a.GetSample()->m_id != b.GetSample()->m_id)
        return false;
    if (a.Key2 == 0) {
        if (a.Key1 && b.Key1)
            return a.Key1 == b.Key1;
        return a.Sample == b.Sample;
    }
    return true;
}

// 0x00C25D50
bool __fastcall operator<(const CSampleRef& a, const CSampleRef& b)
{
    if (a.Key3 != b.Key3)
        return (unsigned long)a.Key3 < (unsigned long)b.Key3;
    if (a.Key2 != b.Key2)
        return (unsigned long)a.Key2 < (unsigned long)b.Key2;
    if ((unsigned long)a.Key2 < 0x8000 && a.GetSample()->m_id != b.GetSample()->m_id)
        return a.GetSample()->m_id < b.GetSample()->m_id;
    if (a.Key2 == 0) {
        if (a.Key1 && b.Key1)
            return (unsigned long)a.Key1 < (unsigned long)b.Key1;
        return a.Sample < b.Sample;
    }
    return false;
}

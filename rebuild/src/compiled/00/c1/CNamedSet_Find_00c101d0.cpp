// CNamedSet::Find(const CString& name, long* pCollisions) -- look an entry up by the Jenkins hash of its name; when the entry found has a non-empty name that differs from the one asked for, count a hash collision; return the entry (or NULL)
// Flags: /EHsc
// Leaf: ?Find@CNamedSet@@QAEPAUCItem@@ABVCString@@PAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C101D0, 214 bytes (`ret 8`). Built under /EHsc. Descriptive names (no PDB
//   covers this library): the manifest's "CAnimationSet_FindAnimation" is propagated. Callers 0x00C196E9, 0x00C1EF0E,
//   0x00C2E6E1, 0x00C2E7C3.
// Callees: CString::GetHash @ 0x00C0DBB0 (the landed "JenkinsHashOfName": JenkinsHash(m_pchData, SafeStrlen, 0)), the
//   index's keyed Find (virtual slot 17, +0x44; the hash passed by reference from a frame local), CString(const char*)
//   @ 0x00C0BFE0 for the "" temporary, the entry's GetName (virtual slot 2, +8), CString::Compare(const char*)
//   @ 0x00C0BCE0, ~CString @ 0x00C0BA40.
// Shape: an explicit `!= CString("")` builds a conditional temporary (VC's constructed-flag word plus bl, EH state 0
//   around it); MFC's operator!=(const CString&, const CString&) converts the second operand through the inline
//   `operator LPCTSTR`, so the temporary's text is read through the constructor's returned pointer (`mov edi,eax ;
//   mov edi,[edi]`) and the name stays in ebp (reading s2.m_pchData directly keeps the name in edi and reads the
//   temporary from the frame); the condition's bool is homed in the dead name slot.
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"
#define FABLE_RETAIL_BANK_SAMPLE_TRIGGERS_PASS23
#define FABLE_RETAIL_CSTRING_COMPARE
#include "libpk/CBankProcessor.h"

inline bool operator!=(const CString& s1, const CString& s2)
{
    return s1.Compare(s2) != 0;
}
inline bool operator!=(const CString& s1, const char* s2)
{
    return s1.Compare(s2) != 0;
}
inline bool operator!=(const char* s1, const CString& s2)
{
    return s2.Compare(s1) != 0;
}

CItem* CNamedSet::Find(const CString& name, long* pCollisions)
{
    unsigned long hash = name.GetHash();
    CItem* entry = Index.FindByKey(hash);
    if (entry && entry->GetName() != CString("")) {
        if (entry->GetName() != name && pCollisions)
            ++*pCollisions;
    }
    return entry;
}

#ifndef FABLE_PASS11_CSTRING_H
#define FABLE_PASS11_CSTRING_H
#include <stddef.h>
#include <stdarg.h>
#ifdef FABLE_RETAIL_CSTRING_FREEDATA
#include "rebuild_abi.h"
#endif
// Retail opt-in (Codex pass 11): no pre-existing engine/CString.h was supplied.
// Layout: real libpk MFC-derived CString has its sole character pointer at +0;
// CStringData is the preceding three native long words at -12, -8 and -4.
// Native SetAt/Replace/FormatV and original MFC CString declarations corroborate.
// Retail opt-in (chunk 750, row 0x00C21040 CSoundEvent::Describe): define FABLE_RETAIL_CSTRING_BUILDERS for the out-of-line
// constructors, destructor and the `__fastcall` stream builders the libpk trace code chains (`mov edx,arg ; mov ecx,eax ; call`;
// the double builder takes its argument on the stack, `fld qword [esp+4]` ... `ret 8`). The spellings are the ones bound to
// these addresses in rebuild/oracles/reloc_bindings.tsv (operator<<(double) 0x00C0DED0 was unbound; same family). Declarations
// only: no layout change.
typedef void (__fastcall* PFNASSERTHOOK)(const char* message);
extern PFNASSERTHOOK g_pfnAssertHook;
struct CDebugBreak { CDebugBreak(); };
#define IsValidString(lpsz) ((lpsz) != NULL)
#define LIB_ASSERT(cond) if (!(cond)) { if (g_pfnAssertHook) g_pfnAssertHook(#cond "\n"); CDebugBreak(); }
struct CStringData {
    long nRefs;
    long nDataLength;
    long nAllocLength;
    char* data() { return (char*)(this + 1); }
};
class CString {
public:
    char* m_pchData;
#ifdef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#ifdef FABLE_RETAIL_CSTRING_APPEND_POINTER
    CString& __fastcall operator<<(const void* pointer);       // 0x00C0DF20: appends the pointer itself with "%p"
#else
    CString& __fastcall operator<<(const unsigned short* text); // Native C0DF20 wide appender.
#endif
#endif
#if defined(FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23) || defined(FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23)
    // Actual MFC methods called by native decoder classification C73A00.
    CString Right(int count) const;
    int CompareNoCase(const char* text) const;
    static int __stdcall SafeStrlen(const char* text);
#endif
    CStringData* GetData() const {
        LIB_ASSERT(m_pchData != NULL)
        return ((CStringData*)m_pchData)-1;
    }
#ifdef FABLE_RETAIL_CSTRING_COMPARE
    // libpk keyed-list comparators (0x00C2DF40 family): MFC's Compare and operator LPCTSTR, as those rows' local models had them. Declaration and inline conversion only.
    int Compare(const char* lpsz) const;                     // 0x00C0BCE0 ?Compare@CString@@QBEHPBD@Z
#ifndef FABLE_RETAIL_CSTRING_BANK_TRIGGER_PASS23             // which declares the same conversion below
    operator const char*() const { return m_pchData; }
#endif
#endif
#ifdef FABLE_RETAIL_CSEGMENTFILE_PASS23
    // Original MFC signature and native C0C200; existing bindings agree on const CString&.
    const CString& operator=(const char* text);
#endif
#ifdef FABLE_RETAIL_CSTRING_BANK_TRIGGER_PASS23
    // MFC conversion/builder and native filename/hash extensions C0E360/C0DBB0.
    operator const char*()const{return m_pchData;}
    CString GetFileNameWithoutExtension()const;
    unsigned long GetHash()const;
    CString& __fastcall operator<<(const CString&);
#endif
#ifdef FABLE_RETAIL_CSTRING_FREEDATA
    static void FABLE_FASTCALL FreeData(CStringData* data); // opt-in (row 0x00C0B900): MFC's name and signature. Declaration only.
#endif
    int GetAllocLength() const { return GetData()->nAllocLength; }
    char* GetBuffer(int nMinBufLength);
    void ReleaseBuffer(int nNewLength = -1);
    void FormatV(const char* lpszFormat, va_list argList);
#ifdef FABLE_RETAIL_CSTRING_BUILDERS
    CString(const char* text);                               // 0x00C0BFE0 ??0CString@@QAE@PBD@Z
    CString(const CString& other);                           // 0x00C0DAB0 ??0CString@@QAE@ABV0@@Z
    ~CString();                                              // 0x00C0BA40 ??1CString@@QAE@XZ
    CString& __fastcall operator<<(const char* text);        // 0x00C0DEC0 ??6CString@@QAIAAV0@PBD@Z
    CString& __fastcall operator<<(unsigned long value);     // 0x00C0DF10 ??6CString@@QAIAAV0@K@Z
    CString& __fastcall operator<<(long value);              // 0x00C0DF00 ??6CString@@QAIAAV0@J@Z
    CString& __fastcall operator<<(double value);            // 0x00C0DED0 ??6CString@@QAIAAV0@N@Z
#endif
#ifdef FABLE_RETAIL_CSTRING_APPEND_UNSIGNED                  // opt-in, declaration only (row 0x00C1A510)
    CString& __fastcall operator<<(unsigned int value);      // 0x00C0DEF0 ??6CString@@QAIAAV0@I@Z
#endif
#ifdef FABLE_RETAIL_CSTRING_ASSIGN_SETAT
    // Opt-in (row 0x00C2E8D0 and its unit; use with FABLE_RETAIL_CSTRING_BUILDERS): MFC strcore.cpp's copy assignment and SetAt, and the checked
    // length. Declarations only: no layout change. FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23 and FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23 declare the length too.
    const CString& operator=(const CString& other);          // 0x00C0C0C0
    void SetAt(int nIndex, char ch);                         // 0x00C0C970
#if !defined(FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23) && !defined(FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23)
    static int __stdcall SafeStrlen(const char* text);       // 0x00C0BCC0
#endif
#endif
#ifdef FABLE_RETAIL_CSTRING_ALLOCCOPY
    // Chunk 767 (row 0x00C0BF90): MFC strcore.cpp AllocCopy / AllocBuffer / Init, the spellings Mid 0x00C0DF50, Right 0x00C0E0F0 and
    // Left 0x00C0E1F0 bind (?AllocCopy@CString@@QBEXAAV1@HHH@Z, ?AllocBuffer@CString@@QAEXH@Z 0x00C0BDA0). Init() is inline in retail:
    // `m_pchData = _afxPchNil` (the nil characters 0x0139C900; the one spelling every landed row binds; wave 25 D4 resolved 2026-11-16, naming/2026-11-16_decisions/).
    void AllocCopy(CString& dest, int nCopyLen, int nCopyIndex, int nExtraLen) const;   // 0x00C0BF90
    void AllocBuffer(int nLen);                              // 0x00C0BDA0
    void Init();
#endif
#if defined(FABLE_RETAIL_CSTRING_DEFAULT_CTOR) && !defined(FABLE_RETAIL_CSTRING_LEFT)
    // Retail opt-in (chunk 871, row 0x00C4B640 PKCBufferedReader::CopyOutOfBuffers): MFC afx.inl's inline default constructor
    // `CString::CString() { Init(); }` alone (retail: `mov eax,[0x0139C900] ; mov [local],eax` in every libpk trace message;
    // FABLE_RETAIL_CSTRING_LEFT declares the same constructor). Needs FABLE_RETAIL_CSTRING_ALLOCCOPY (Init).
    CString() { Init(); }
#endif
#ifdef FABLE_RETAIL_CSTRING_DEFAULT_CTOR_DECL
    CString();                                               // opt-in (row 0x00C0B200): called out of line at 0x00C08880, as the element constructor of an array
#endif
#ifdef FABLE_RETAIL_CSTRING_LEFT
    // Chunk 870 (row 0x00C0E1F0 CString::Left): MFC strcore.cpp `CString::Left(int nCount) const` (?Left@CString@@QBE?AV1@H@Z) and
    // the inline default constructor (afx.inl `CString::CString() { Init(); }`) the body's empty `dest` uses. Needs
    // FABLE_RETAIL_CSTRING_ALLOCCOPY (Init, AllocCopy) and FABLE_RETAIL_CSTRING_BUILDERS (copy constructor, destructor).
    CString() { Init(); }
    CString Left(int nCount) const;
#endif
#ifdef FABLE_RETAIL_CSTRING_MAKEUPPER
    // agentNF19 (row 0x00C0C910): MFC strcore.cpp `void CString::MakeUpper() { CopyBeforeWrite(); _tcsupr(m_pchData); }`
    // (?MakeUpper@CString@@QAEXXZ, the spelling caller 0x00C2E610 binds) and CopyBeforeWrite 0x00C0BE20 (?CopyBeforeWrite@CString@@QAEXXZ,
    // bound by 0x00C0C630: `cmp [data-0Ch],1 ; jle` = unshare when nRefs > 1). Declarations only: no layout change.
    void CopyBeforeWrite();                                  // 0x00C0BE20
    void MakeUpper();                                        // 0x00C0C910
#endif
#ifdef FABLE_RETAIL_CSTRING_MAKELOWER
    // WH4A-CSTRING (F-WB1-CSTRING; rows 0x00C0C930 / 0x00C0C950): MakeUpper's two siblings, MFC strcore.cpp
    // `void CString::MakeLower() { CopyBeforeWrite(); _tcslwr(m_pchData); }` (?MakeLower@CString@@QAEXXZ; MSVCR71 _strlwr, IAT 0x01440030)
    // and `void CString::MakeReverse() { CopyBeforeWrite(); _tcsrev(m_pchData); }` (?MakeReverse@CString@@QAEXXZ; _strrev, IAT 0x014401B8).
    // Needs FABLE_RETAIL_CSTRING_MAKEUPPER (CopyBeforeWrite). libpk has no PDB: descriptive names. Declarations only: no layout change.
    void MakeLower();                                        // 0x00C0C930
    void MakeReverse();                                      // 0x00C0C950
#endif
#ifdef FABLE_RETAIL_CSTRING_SPAN
    // Chunk 897 (rows 0x00C0E2C0 / 0x00C0E310): MFC strcore.cpp `CString::SpanIncluding(LPCTSTR) const`
    // (?SpanIncluding@CString@@QBE?AV1@PBD@Z) and `SpanExcluding` (?SpanExcluding@CString@@QBE?AV1@PBD@Z):
    // ASSERT(IsValidString(lpszCharSet)) ("IsValidString(lpszCharSet)\n" @ 0x012B1F18), then `return Left(_tcs(c)spn(...))`
    // (Left 0x00C0E1F0). Needs FABLE_RETAIL_CSTRING_LEFT (and so ALLOCCOPY + BUILDERS). Declarations only: no layout change.
    CString SpanIncluding(const char* lpszCharSet) const;    // 0x00C0E2C0
    CString SpanExcluding(const char* lpszCharSet) const;    // 0x00C0E310
#endif
};
#ifdef FABLE_RETAIL_CSTRING_ALLOCCOPY
extern char* _afxPchNil;                                     // 0x0139C900
inline void CString::Init() { m_pchData = _afxPchNil; }
#endif
#endif

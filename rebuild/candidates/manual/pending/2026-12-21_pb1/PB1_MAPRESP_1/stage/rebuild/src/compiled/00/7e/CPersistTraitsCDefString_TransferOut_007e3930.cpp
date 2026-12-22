// CPersistTraits<CDefString>::TransferOut(CPersistContext*, CCharString*, const CDefString*) -- append the def string's text to the text save, quoted
// Leaf: ?TransferOut@?$CPersistTraits@VCDefString@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCDefString@@@Z
// Name fix (PB1, kit PB1_MAPRESP_1): self respelt from the pointer form
//   ?TransferOut@?$CPersistTraits@VCDefString@@@@QAEXPAVCPersistContext@@PAVCCharString@@PBVCDefString@@@Z to the Ego_r.pdb / FableWin.pdb
//   reference form ?TransferOut@?$CPersistTraits@VCDefString@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCDefString@@@Z (symbol map P1/P2)
//   that the landed caller 0x007E3900 already binds (same code). 0x00F334A0 still binds a third made-up spelling (unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E3930, 149 bytes (+ int3 padding), `ret 0Ch` (__fastcall, the empty traits `this` is unused).
// Callees: CDefStringTable::GetString(long) @ 0x009D49B0 on GDefStringTable 0x013CA828 (hidden CCharString result),
//   CCharString::CCharString(const char*, long) @ 0x0099EBF0, operator+(const CCharString&, const char*) @ 0x0099F600,
//   operator+(const CCharString&, const CCharString&) @ 0x0099F570 (both __fastcall, hidden result in ecx),
//   CCharString::operator+=(const CCharString&) @ 0x0099F0A0, ~CCharString @ 0x0099EAE0. Strings: "\"" 0x0122DF24,
//   "" 0x0122D70E.
// Layout: CDefString is the 4-byte def-string-table index.
// Shape: the text is looked up into a named local first (homed in the dead value-argument slot, destroyed last), then
//   `*out += CCharString("") + "\"" + text + "\"";` (right-to-left evaluation, four temporaries destroyed in reverse
//   order), as the CWideString twin 0x0040E840. Speed-optimised (default) TU.
class CCharStringData;
class CPersistContext;
class CCharString { public:
    CCharStringData* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
    const CCharString& operator+=(const CCharString& other);  // 0x0099F0A0
};
CCharString __fastcall operator+(const CCharString& left, const char* right);          // 0x0099F600
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570

class CDefStringTable {
public:
    CCharString GetString(long) const;   // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)                // 0x013CA828

class CDefString { public:
    long Index;                                         // +0x00
};

template<class T> struct CPersistTraits;
template<> struct CPersistTraits<CDefString> {
    void TransferOut(CPersistContext& context, CCharString& out, const CDefString& value);
};

void CPersistTraits<CDefString>::TransferOut(CPersistContext& context, CCharString& out, const CDefString& value)
{
    CCharString text = GDefStringTable.GetString(value.Index);
    out += CCharString("") + "\"" + text + "\"";
}
// CFrontEndManager::GenerateAboutMessage() -- build the front end's "about" text: every entry of the TEXT_GUI_MENU_ABOUT_MESSAGE_PART_1 text group, one line each, then the string the registry holds under the product key (when not empty), then every entry of PART_2
// Leaf: GenerateAboutMessage
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00594FDB, length 0x247 bytes, `ret 4` (`this` unused; CWideString by hidden pointer).
//   Frame-pointer size TU: `#pragma optimize("y", off)` + `("s", on)` (the landed CFrontEndManager rows).
// Callees: CCharString(const char*, long) 0x0099EBF0 / dtor 0x0099EAE0 / GetCRC 0x00404310, NGameText::CDataBank::LookupValue
//   0x009CC410 / GetPGroup 0x009C8890 / GetPGroupEntry 0x009C9070, NGameText::CGroupEntry::GetText 0x009C7A40, CWideString()
//   0x0099AED0 / (const wchar_t*) 0x0099B6B0 / copy 0x0099B720 / dtor 0x0099B510 / operator+=(const CWideString&) 0x0099B8D0 /
//   operator+=(const wchar_t*) 0x0099B940 / GetLength 0x0099B220, CSystemRegistry(const CWideString&, long) 0x0099CF10 /
//   GetString 0x0099D000 / dtor 0x0099CF70. Globals: the front-end component 0x013B871C (text bank +0x60), the registry key path
//   0x013BCA30 and value name 0x013BCA34 (CWideString globals). Literals: L"\n\n" 0x01249F28, L"" 0x0122D70C.
// Layout: `this` is unused; engine/CFrontEndManager.h declares no methods (as the other landed CFrontEndManager rows, a local view).
// Shape: the group's entry list is reached through a reference into a counted temporary (released, and nulled, before the
//   loop); the per-entry counted temporary is released after the text is appended; the two parts are written out in full;
//   the counted-pointer release and the vector accessors need __forceinline in this size TU; `entries[i]` returns a reference
//   (`push [eax+edi*4]`); the registry default is an implicit L"" conversion; a non-static member gives `ret 4`.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
class CWideString { public:
    void* PStringData;
    CWideString();                                         // 0x0099AED0
    CWideString(const unsigned short* text);               // 0x0099B6B0
    CWideString(const CWideString& other);                 // 0x0099B720
    ~CWideString();                                        // 0x0099B510
    const CWideString& operator+=(const CWideString& other);   // 0x0099B8D0
    const CWideString& operator+=(const unsigned short* text); // 0x0099B940
    long GetLength() const;                                // 0x0099B220
};
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);       // 0x0099EBF0
    ~CCharString();                                        // 0x0099EAE0
    unsigned long GetCRC() const;                          // 0x00404310
};
struct CRefVirtual {
    virtual void v00();
    virtual void Destroy() const;                                // slot 1
};
struct CRefCounted {
    mutable long m_count;
    FABLE_FORCEINLINE void DecRef() const { --m_count; }
    FABLE_FORCEINLINE long GetRefCount() const { return m_count; }
};
struct CRefBase : CRefVirtual, CRefCounted {
    FABLE_FORCEINLINE void ReleaseTemporary() const { DecRef(); if (GetRefCount() == 0) Destroy(); }
};
template <class T> class CIVCountedPointer { public:
    T* Data;
    FABLE_FORCEINLINE ~CIVCountedPointer() { if (Data) { Data->ReleaseTemporary(); Data = 0; } }
    FABLE_FORCEINLINE T* operator->() const { return Data; }
};
struct CTagArray {
    unsigned long* First;
    unsigned long* Last;
    unsigned long* Capacity;
    FABLE_FORCEINLINE long size() const { return Last - First; }
    FABLE_FORCEINLINE const unsigned long& operator[](unsigned long i) const { return First[i]; }
};
namespace NGameText {
class CGroupEntry : public CRefBase { public:              // NGameText group: its entry tags at +0x1c
    unsigned char _pad08[0x1c - 8];
    CTagArray     Entries;                                 // +0x1c
};
}
using NGameText::CGroupEntry;
namespace NGameText {
class CTextEntry : public CRefBase { public:
    CWideString GetText() const;                           // 0x009C7A40
};
}
using NGameText::CTextEntry;
// NF47 (round 7): 0x009CC410 is Ego_r.pdb 0x00B1A5C0 / FableWin.pdb 0x02F978C0 ?FindIndexBySymbolCRC@CBankFile@@QBEKK@Z, called on the
//   game text bank (NGameText::CDataBank : CBankFile); was the made-up NGameText::CDataBank::LookupValue (in neither PDB). Its CBankFile base comes from engine/CBankFile.h; the row's own CDataBank model otherwise stays.
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#include "engine/CBankFile.h"

namespace NGameText {
class CDataBank : public CBankFile { public:                                         // NGameText::CDataBank
    CIVCountedPointer<const CGroupEntry> GetPGroupEntry(unsigned long tag, bool load) const;   // 0x009C8890
    CIVCountedPointer<const CTextEntry> GetPTextEntry(unsigned long tag, bool load) const;  // 0x009C9070
};
}
using NGameText::CDataBank;
// NF47 (round 7): 0x013B871C is ?m_pNewFrontendGameComponent@CNewFrontendGameComponent@@0PAV1@A (private static, read through the
//   inline CNewFrontendGameComponent::Get(), engine/CNewFrontendGameComponent.h), m_pTextBank +0x60 through the inline GetTextBank(); was the stand-in g_pNewFrontendGameComponent (and the local CNewFrontendGameComponent model).
#include "engine/CNewFrontendGameComponent.h"
// Naming (NF481 gen): 0x013BCA34 ?PID_KEY_NAME@CSystemRegistry@@2VCWideString@@B (was ?g_RegistryAboutValue@@3VCWideString@@A, DATA); 0x013BCA30 ?GAME_LOCAL_MACHINE_REG_KEY@CSystemRegistry@@2VCWideString@@B (was ?g_RegistryProductKey@@3VCWideString@@A, DATA)
class CSystemRegistry {
public:
    CSystemRegistry(const CWideString& subKey, long rootSelection);   // 0x0099CF10
    ~CSystemRegistry();                                    // 0x0099CF70
    CWideString GetString(const CWideString& valueName, const CWideString& defaultValue) const;   // 0x0099D000
private:
    void* m_vfptr_or_root;
    void* m_key;
public: static CWideString const PID_KEY_NAME;  /* NF481: PDB member added to the row's model */ public: static CWideString const GAME_LOCAL_MACHINE_REG_KEY;  /* NF481: PDB member added to the row's model */ };
                   // 0x013BCA30
                   // 0x013BCA34

struct CFrontEndManager {
    CWideString GenerateAboutMessage();
};

CWideString CFrontEndManager::GenerateAboutMessage()
{
    const CDataBank* bank = &CNewFrontendGameComponent::Get()->GetTextBank();
    CWideString message;
    long tag = bank->FindIndexBySymbolCRC(CCharString("TEXT_GUI_MENU_ABOUT_MESSAGE_PART_1").GetCRC());
    if (tag > 0) {
        const CTagArray& entries = bank->GetPGroupEntry(tag, true)->Entries;
        for (unsigned long i = 0; i < entries.size(); ++i) {
            message += bank->GetPTextEntry(entries[i], true)->GetText();
            message += (const unsigned short*)L"\n\n";
        }
    }
    CSystemRegistry registry(const_cast<CWideString&>(CSystemRegistry::GAME_LOCAL_MACHINE_REG_KEY), 1);
    CWideString value = registry.GetString(const_cast<CWideString&>(CSystemRegistry::PID_KEY_NAME), (const unsigned short*)L"");
    if (value.GetLength()) {
        message += value;
        message += (const unsigned short*)L"\n\n";
    }
    tag = bank->FindIndexBySymbolCRC(CCharString("TEXT_GUI_MENU_ABOUT_MESSAGE_PART_2").GetCRC());
    if (tag > 0) {
        const CTagArray& entries = bank->GetPGroupEntry(tag, true)->Entries;
        for (unsigned long i = 0; i < entries.size(); ++i) {
            message += bank->GetPTextEntry(entries[i], true)->GetText();
            message += (const unsigned short*)L"\n\n";
        }
    }
    return message;
}
// NUISystem::CFrontEndManager::GenerateAboutMessage() const -- build the front end's "about" text: every entry of the TEXT_GUI_MENU_ABOUT_MESSAGE_PART_1 text group, one line each, then the string the registry holds under the product key (when not empty), then every entry of PART_2
// Leaf: ?GenerateAboutMessage@CFrontEndManager@NUISystem@@IBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00594FDB, length 0x247 bytes, `ret 4` (`this` unused; CWideString by hidden pointer).
//   Frame-pointer size TU: `#pragma optimize("y", off)` + `("s", on)` (the landed CFrontEndManager rows).
// Callees: CCharString(const char*, long) 0x0099EBF0 / dtor 0x0099EAE0 / GetCRC 0x00404310, NGameText::CDataBank::LookupValue
//   0x009CC410 / GetPGroup 0x009C8890 / GetPGroupEntry 0x009C9070, NGameText::CGroupEntry::GetText 0x009C7A40, CWideString()
//   0x0099AED0 / (const wchar_t*) 0x0099B6B0 / copy 0x0099B720 / dtor 0x0099B510 / operator+=(const CWideString&) 0x0099B8D0 /
//   operator+=(const wchar_t*) 0x0099B940 / GetLength 0x0099B220, CSystemRegistry(const CWideString&, long) 0x0099CF10 /
//   GetString 0x0099D000 / dtor 0x0099CF70. Globals: the front-end component 0x013B871C (text bank +0x60), the registry key path
//   0x013BCA30 and value name 0x013BCA34 (CWideString globals). Literals: L"\n\n" 0x01249F28, L"" 0x0122D70C.
// Layout: `this` is unused. All classes but CSystemRegistry come from their shared headers.
// Shape: the group's entry list is reached through a reference into a counted temporary (released, and nulled, before the
//   loop); the per-entry counted temporary is released after the text is appended; the two parts are written out in full;
//   the counted-pointer release needs __forceinline in this size TU; `entries.begin()[i]` is pushed in place
//   (`push [eax+edi*4]`); the registry default is an implicit L"" conversion; a non-static member gives `ret 4`.
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_CFRONTENDMANAGER_BUILDCOMPONENTS
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NGAMETEXT_GROUPENTRY
#include "engine/CArray.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CNewFrontendGameComponent.h"
#include "fable_compiler.h"
#include "stlport/fable_map.h"
#include "engine/CFrontEndManager.h"#pragma optimize("y", off)
#pragma optimize("s", on)

// engine/CSystemRegistry.h declares neither GetString nor the two key names.
class CSystemRegistry {
public:
    CSystemRegistry(const CWideString& subKey, long rootSelection);   // 0x0099CF10
    ~CSystemRegistry();                                    // 0x0099CF70
    CWideString GetString(const CWideString& valueName, const CWideString& defaultValue) const;   // 0x0099D000
private:
    void* m_vfptr_or_root;
    void* m_key;
public: static CWideString const PID_KEY_NAME;
    static CWideString const GAME_LOCAL_MACHINE_REG_KEY; };

CWideString NUISystem::CFrontEndManager::GenerateAboutMessage() const
{
    const NGameText::CDataBank* bank = &CNewFrontendGameComponent::Get()->GetTextBank();
    CWideString message;
    long tag = bank->FindIndexBySymbolCRC(CCharString("TEXT_GUI_MENU_ABOUT_MESSAGE_PART_1").GetCRC());
    if (tag > 0) {
        const CArray<long>& entries = bank->GetPGroupEntry(tag, true)->Entries;
        for (unsigned long i = 0; i < entries.size(); ++i) {
            message += bank->GetPTextEntry(entries.begin()[i], true)->GetText();
            message += L"\n\n";
        }
    }
    CSystemRegistry registry(const_cast<CWideString&>(CSystemRegistry::GAME_LOCAL_MACHINE_REG_KEY), 1);
    CWideString value = registry.GetString(const_cast<CWideString&>(CSystemRegistry::PID_KEY_NAME), L"");
    if (value.GetLength()) {
        message += value;
        message += L"\n\n";
    }
    tag = bank->FindIndexBySymbolCRC(CCharString("TEXT_GUI_MENU_ABOUT_MESSAGE_PART_2").GetCRC());
    if (tag > 0) {
        const CArray<long>& entries = bank->GetPGroupEntry(tag, true)->Entries;
        for (unsigned long i = 0; i < entries.size(); ++i) {
            message += bank->GetPTextEntry(entries.begin()[i], true)->GetText();
            message += L"\n\n";
        }
    }
    return message;
}

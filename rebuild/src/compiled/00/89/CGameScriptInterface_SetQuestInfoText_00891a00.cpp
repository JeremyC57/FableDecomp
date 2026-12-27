// CGameScriptInterface::SetQuestInfoText(const char* symbol) const -- look the game-text symbol up in the text bank
// and show its text as the body text of the player GUI's quest-info panel
// Leaf: ?SetQuestInfoText@CGameScriptInterface@@UBEXPBD@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pEngine (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00891A00, length 192 bytes, `ret 4`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, the CRC CCRC::Calc @ 0x004014A0 (`__fastcall(seed,
// data, length)`), NGameText::NGameText::CDataBank::LookupValue @ 0x009CC410 (the bank's CRC -> tag map at +0xD0, 0 when
// absent; labelled CVectorMap::LookupValue), ~CCharString @ 0x0099EAE0, NGameText::CDataBank::GetPGroupEntry(unsigned
// long, bool) const @ 0x009C9070, NGameText::CGroupEntry::GetText() const @ 0x009C7A40, CWideString::operator= @
// 0x0099B7D0, ~CWideString @ 0x0099B510, the entry's slot 1 on release. Globals: the engine 0x013B86A0 (+0x14 the
// game-text bank), the player GUI 0x013B8790; "" @ 0x0129AAF4.
// Layout: CPlayerGui PDrawQuestInfo +0x1C8 (PDB +0x1D0), NPlayerGui::CDrawQuestInfo Name +0x50 / Text +0x54 (PDB
// +0x60/+0x64).
// Shape: the bank is a named local (edi across the calls); the symbol is an unnamed CCharString temporary whose inline
// GetCRC() evaluates the length then the chars (`Calc(0, chars, length)`, arguments right to left); the counted group
// entry lands in the dead `symbol` argument slot and its dtor is the null-tested inline ReleaseTemporary; the
// GetText() wide-string temporary takes the `push ecx` frame word.

class CCRC { public: static unsigned long __fastcall Calc(unsigned long seed, const void* data, unsigned long length); };   // 0x004014A0

class CCharStringData { public:
    char* PData;                          // +0x00
    unsigned long StringLength;           // +0x04
};
class CCharString {
public:
    CCharStringData* PStringData;
    CCharString(const char* text, long length);     // 0x0099EBF0
    ~CCharString();                                 // 0x0099EAE0
    unsigned long GetLength() const { return PStringData == 0 ? 0 : PStringData->StringLength; }
    const char* GetString() const { return PStringData == 0 ? "" : PStringData->PData; }
    unsigned long GetCRC() const { return CCRC::Calc(0, GetString(), GetLength()); }
};

class CWideString {
public:
    void* PStringData;
    ~CWideString();                                 // 0x0099B510
    const CWideString& operator=(const CWideString& other);   // 0x0099B7D0
};

struct CRefCounted {
    mutable long m_count;
    void DecRef() const { --m_count; }
    long GetRefCount() const { return m_count; }
};
struct CRefVirtual {
    virtual void v00();
    virtual void Destroy() const;                         // slot 1
};
namespace NGameText {
class CTextEntry : public CRefVirtual, public CRefCounted { public:
    CWideString GetText() const;                    // 0x009C7A40
    void ReleaseTemporary() const
    {
        DecRef();
        if (GetRefCount() == 0)
            Destroy();
    }
};
}
template <class T> class CIVCountedPointer { public:
    T* Data;
    ~CIVCountedPointer() { if (Data) Data->ReleaseTemporary(); }
    T* operator->() const { return Data; }
};
// NF47 (round 7): 0x009CC410 is Ego_r.pdb 0x00B1A5C0 / FableWin.pdb 0x02F978C0 ?FindIndexBySymbolCRC@CBankFile@@QBEKK@Z, called on the
//   game text bank (NGameText::CDataBank : CBankFile); was the made-up NGameText::CDataBank::LookupValue (in neither PDB). Its CBankFile base comes from engine/CBankFile.h; the row's own CDataBank model otherwise stays.
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#include "engine/CBankFile.h"

namespace NGameText {
class CDataBank : public CBankFile {
public:
    CIVCountedPointer<const CTextEntry> GetPTextEntry(unsigned long tag, bool b) const;   // 0x009C9070
public:
};
}
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad00[0x14];
    NGameText::CDataBank* PGameTextDataBank;        // +0x14
};

namespace NPlayerGui {
class CDrawQuestInfo { public:
    unsigned char _pad00[0x50];
    CWideString Name;                               // +0x50
    CWideString Text;                               // +0x54
};
}
#include "engine/CCountedPointer.h"
class CPlayerGui { public:
    unsigned char _pad000[0x1c8];
    CCountedPointer<NPlayerGui::CDrawQuestInfo> PDrawQuestInfo;   // +0x1C8
    NPlayerGui::CDrawQuestInfo& GetQuestInfo() { return *PDrawQuestInfo; }
};
#include "engine/CTBaseSingletonNoDefaultAlloc.h"   // 0x013B8790 = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass (Ego_r.pdb, FableWin.pdb)

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::SetQuestInfoText(const char* symbol) const
{
    NGameText::CDataBank* bank = CMainGameComponent::Get()->PGameTextDataBank;
    unsigned long tag = bank->FindIndexBySymbolCRC(CCharString(symbol, -1).GetCRC());
    if (tag > 0) {
        CIVCountedPointer<const NGameText::CTextEntry> entry = bank->GetPTextEntry(tag, true);
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetQuestInfo().Text = entry->GetText();
    }
}
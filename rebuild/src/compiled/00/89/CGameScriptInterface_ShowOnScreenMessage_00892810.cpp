// CGameScriptInterface::ShowOnScreenMessage(const C2DVector& position, const CCharString& text, const CRGBColour& colour, const CCharString& fontName) const -- show the text through the game UI singleton (0x013B8790, 0x0043A2A0) as a wide string (CCharString::ToWideString @ 0x0099E480) with the three other arguments; the temporary is destroyed afterwards (0x0099B510)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00892810, length 55 bytes.
// Callees: CCharString::ToWideString @ 0x0099E480 (hidden result pointer), CPlayerGui::AddScriptScreenText @ 0x0043A2A0, CWideString::~CWideString @ 0x0099B510. Shape: no frame: the wide temporary is homed in the dead slot of the last argument, the UI pointer taken into esi before the pushes, `ret 10h`.
// Leaf: ?ShowOnScreenMessage@CGameScriptInterface@@UBEXABVC2DVector@@ABVCCharString@@ABVCRGBColour@@1@Z
// Name fix (PLAN3 S2_E2Y, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CGameScriptInterface);
//   the local model declares it public virtual const, taking the PDB (const C2DVector&, const CCharString&, const CRGBColour&, const CCharString&) (forward-declared;
//   the third of the three overloads: 0x00892780 and 0x008927B0 hold the other two, in Ego_r order); its callee is CPlayerGui::AddScriptScreenText (Ego_r.pdb, FableWin.pdb).
struct CDisplayEngine_Retail;
struct CPlayerManager_Retail;
struct CMainGameComponent_Retail;
struct CDefinitionManager_Retail;
class CWorld;
class CCharString;
class C2DVector;                                       // the PDB parameter type (forward declaration)
class CScriptThing;
struct CDefPointer_Retail;
typedef unsigned short wchar_t;                // VC7.1 without /Zc:wchar_t: the type of L""
struct CCharStringData_Retail { const char* m_pData; unsigned long m_length; };   // CBasicString<char>: PData, StringLength
class CWideString { public:
    void* PStringData;
    CWideString(const CWideString& other);         // 0x0099B720
    ~CWideString();                                // 0x0099B510
    bool operator!=(const wchar_t* text) const;    // 0x0099B150
};
class CCharString { public:
    CCharStringData_Retail* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                 // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
    CWideString ToWideString() const;               // 0x0099E480
    const char* GetString() const { return m_pData == 0 ? "" : m_pData->m_pData; }   // inline: "" @ 0x0129AAF4 without a data block (the null case falls through)
    unsigned long GetLength() const { return m_pData == 0 ? 0 : m_pData->m_length; }
};
struct CThing_Retail;
struct CFontBank_Retail;
class CRGBColour;
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_ADDSCRIPTSCREENTEXT_DECL
#include "engine/CPlayerGui.h"   // Get() reads CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass 0x013B8790 (Ego_r.pdb, FableWin.pdb)
struct CMainGameComponent_Retail {
    unsigned char    _pad[0x1614c];
    CFontBank_Retail* m_pFontBank;               // +0x1614c
};
class CGameScriptInterface { public:
    virtual void v000();
    CWorld*                     World;              // +0x04 (engine/CGameScriptInterface.h)
    CMainGameComponent_Retail*  Component;          // +0x08
    CDisplayEngine_Retail*      DisplayEngine;      // +0x0c
    CDefinitionManager_Retail*  DefinitionManager;  // +0x10
    CPlayerManager_Retail*      PlayerManager;      // +0x14
    long GetTextIDFromSymbol(const CCharString& symbol) const;   // 0x006E77F0 (labelled LTextSystem::GetIDFromSymbol; `this` is unused)
protected:
    long GetMinWorldFrameForMessages() const;   // 0x006E7510
    long GetMaxWorldFrameForMessages() const;       // 0x006E7530
public:
    virtual void ShowOnScreenMessage(const C2DVector& position, const CCharString& text, const CRGBColour& colour, const CCharString& fontName) const;
};

void CGameScriptInterface::ShowOnScreenMessage(const C2DVector& position, const CCharString& text, const CRGBColour& colour, const CCharString& fontName) const
{
    CPlayerGui::Get().AddScriptScreenText(text.ToWideString(), position, colour, fontName);
}
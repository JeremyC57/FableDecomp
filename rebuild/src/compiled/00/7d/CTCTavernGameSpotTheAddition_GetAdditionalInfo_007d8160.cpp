// CTCTavernGameSpotTheAddition::GetAdditionalInfo() -- the def's "additional info" text followed by "<round>/<rounds>": the current round + 1 and the number of rounds in the spot-the-addition def
// Leaf: ?GetAdditionalInfo@CTCTavernGameSpotTheAddition@@UAE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007D8160, 299 bytes (`ret 4`, CWideString by hidden pointer);
// CTCTavernGameSpotTheAddition vtable 0x0126F814 slot 46 (Ego_r.pdb `?GetAdditionalInfo@CTCTavernGameSpotTheAddition@@UAE?AVCWideString@@XZ`;
// the manifest row says "vfunc_46").
// Callees: CTCTavernGame::GetDef(CDefPointer*) 0x005EA000; CDefClassBase::GetSubDef<CTavernGameSpotTheAdditionDef>
//          (CDefPointer<const CTavernGameSpotTheAdditionDef>*) 0x007D9A80 (on the owner's def class, owner +0x70; its body
//          names "CTavernGameSpotTheAdditionDef"); GFIntToCharString(long) 0x0099F830 (`__fastcall`, hidden result in ecx);
//          CCharString::ToWideString() const 0x0099E480; CTCTavernGame::GetText(unsigned long) 0x005E9E70;
//          operator+(const CWideString&, const CWideString&) 0x0099BE70 and operator+(const CWideString&, const wchar_t*)
//          0x0099BF30 (both `__fastcall`); ~CWideString 0x0099B510; ~CCharString 0x0099EAE0; the defs' slot 1 on release.
// Layout (retail): CTCBase::Owner +0x04, CThing def class +0x70; CTavernGameDef::AdditionalInfo +0xc0;
//          CTavernGameSpotTheAdditionDef::ItemsPerRound (STLport vector<long>, 12 bytes) +0x44 (PDB +0x48: Knicknacks
//          is 12 bytes in retail); CTCTavernGameSpotTheAddition::CurrentRound +0xf0 (PDB +0x108).
// Shape: as the ShoveHaPenny override 0x007CFF40, but the round count is the inline `size()` of a vector member, which
//        is not a dereference of the def pointer, so the sub-def's release keeps its null test (`test edi,edi ; je`).
// NF49 (round 7): the string and def classes come from the shared headers (were local CWideString / CCharString / CRefCounted / CDefVirtual / CDefBase / CLongVector / CTavernGameDef / CTavernGameSpotTheAdditionDef / CDefPointer / CSpotTheAdditionDefPointer / CDefClassBase models
// and a same-TU stand-in GetSubDef body): the call at 0x007D9A80 is the member template
// ??$GetSubDef@VCTavernGameSpotTheAdditionDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameSpotTheAdditionDef@@@@@Z (Ego_r.pdb / FableWin.pdb), its body visible
// and kept out of line (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, the 0x0066BC10 idiom); GFIntToCharString / the CWideString
// operator+ overloads / CCharString::ToWideString are the fable_string.h / engine/fable_script_text.h declarations.
#include <stddef.h>   // wchar_t = unsigned short under VC7.1 without /Zc:wchar_t
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameSpotTheAdditionDef.h"
#include "engine/CDefClassBase_GetSubDef.h"

class CThing { public:
    unsigned char  _pad_0x00[0x70];
    CDefClassBase* DefClass;                    // +0x70
};

class CTCTavernGame { public:
    virtual void v00();
    CThing*       Owner;                        // +0x04
    void GetDef(CDefPointer<const CTavernGameDef>* out);    // 0x005EA000
    CWideString GetText(unsigned long id);      // 0x005E9E70
    unsigned char _pad_0x08[0xe8];
    long          CurrentRound;                 // +0xf0
};

struct CTCTavernGameSpotTheAddition : CTCTavernGame {
    virtual CWideString GetAdditionalInfo();
};

CWideString CTCTavernGameSpotTheAddition::GetAdditionalInfo()
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    CDefPointer<const CTavernGameSpotTheAdditionDef> spotDef;
    Owner->DefClass->GetSubDef(&spotDef);
    return GetText(def->AdditionalInfo) + GFIntToCharString(CurrentRound + 1).ToWideString() + L"/"
         + GFIntToCharString(spotDef->ItemsPerRound.size()).ToWideString();
}
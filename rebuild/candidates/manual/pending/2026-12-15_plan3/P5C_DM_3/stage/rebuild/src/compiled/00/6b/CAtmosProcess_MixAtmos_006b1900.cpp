// CAtmosProcess::MixAtmos(const CCharString& from, const CCharString& to, float mix, float time) -- when the sound manager exists, fetch the first atmos def by name and hand the mix to the sound manager
// Leaf: ?MixAtmos@CAtmosProcess@@QAEXABVCCharString@@0MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B1900, 94 bytes, thiscall (this unused), `ret 10h`.
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CSoundManagerLH model is gone and its slots carry the header names (the local MixAtmos slot -> CASoundManager::SetChannelGain slot 40; the row keeps its own Ego_r name CAtmosProcess::MixAtmos).
// Identity (probable): Ego_r.pdb ?MixAtmos@CAtmosProcess@@QAEXABVCCharString@@0MM@Z is the only (const CCharString&,
//   const CCharString&, float, float) member in either PDB name set; the callers (the atmosphere code at 0x006B1A20 /
//   0x006B2260 and CTCSoundAtmosphereVillage 0x007F53B0) push two string references, 1.0f and 2000.0f. The catalog
//   label "CGameScriptInterface::SetQuestInfoName" is propagated (that PDB function takes one const char*).
// Callees: CGameDefinitionManager::Get() 0x0044C6B0 (Ego_r.pdb static __fastcall, returns CGameDefinitionManager&),
//   the definition manager's by-name def lookup 0x006B2660 (landed under the invented spelling
//   CDefinitionManager::GetDef_006b2660(const CCharString&, CDefPointer&); its def type is unproven -- reused as landed,
//   see NOTES "Review at landing"), the sound manager's virtual slot 40 (+0xA0, CSoundManagerLH vtable 0x0129D2C4 slot
//   40 = 0x00A3EED0, descriptive name), the def's virtual slot 1 (+4) when its count drops to zero.
// Globals: the sound manager pointer 0x013B8394 (landed spellings vary; this one is the CSoundManagerLH form).
// Shape: a zeroed def-pointer local released behind a null test after the virtual call.
// Naming (P5C_DM_3): 0x006B2660 is the member template CDefinitionManager::GetDef<CSoundThemeDef>(const CCharString&,
//   CDefPointer<const T>*) const (Ego_r.pdb / FableWin.pdb; the spelling the binder 0x006B1D30 already takes). The row-local
//   CDefPointer / CDefinitionManager stand-ins and the noinline GetDef_006b2660 stand-in body are replaced by the engine headers;
//   the TU's copy of GetDef<CSoundThemeDef> is the header's by-name body (Get, then the re-reading SetDynamicCast), the same
//   bytes as its home.
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
class CSoundThemeDef;
#include "engine/CASoundManager.h"

class CAtmosProcess {
public:
    long DayNightState;                            // +0x00
    void MixAtmos(const CCharString& from, const CCharString& to, float mix, float time);
};

void CAtmosProcess::MixAtmos(const CCharString& from, const CCharString& to, float mix, float time)
{
    if (PSoundManager) {
        CDefPointer<const CSoundThemeDef> def;
        CGameDefinitionManager::Get().GetDef(from, &def);
        PSoundManager->SetChannelGain(from, to, mix, time);
    }
}
// CTCAtmosPlayer::OnSerialise(CPersistContext& context, bool) -- persist the atmos def by name: saving writes the def-name handle of AtmosDefIndex, loading reads the name and looks its global index up again
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E36A0, length 192 bytes, `ret 8`.
// Callees: CDefinitionManager::Get @ 0x0044C6B0 (__fastcall), CDefinitionManager::GetDefNameFromGlobalIndex @ 0x009ACCC0
// (CDefString by hidden pointer), CPersistContext::Transfer<long>(const char*, long&, const long&) @ 0x007E39D0,
// CCharString() @ 0x0099E4B0, CCharString(const CCharString&) @ 0x0099EC30, ~CCharString @ 0x0099EAE0,
// CPersistContext::Transfer(const char*, CCharString&, const CCharString&) @ 0x004109A0, CDefinitionManager::
// GetDefGlobalIndexFromName @ 0x009AD410; the name literal "AtmosName" @ 0x01270520.
// Layout = Ego_r.pdb CTCAtmosPlayer (20 bytes): CTCBase, PSoundEmitter +0x0C, AtmosDefIndex +0x10; CPersistContext mode +0x18.
// Shape: both arms home a local in the dead `context` slot (the save default -1, the load name); the load default is an
// inline by-value empty string (built, copied into the argument temporary, destroyed: no NRVO); the def-manager singleton
// is fetched after the call arguments are pushed.
class CCharString { public:
    void* PStringData;
    CCharString();                                      // 0x0099E4B0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
};
inline CCharString EmptyString() { CCharString empty; return empty; }
class CDefString { public:                                     // 4-byte def-name handle (user constructor: hidden-pointer return)
    long m_tablePos;
    CDefString();
};
class CDefinitionManager { public:
    CDefString GetDefNameFromGlobalIndex(long index) const;   // 0x009ACCC0 (Ego_r.pdb, const)
    long GetDefGlobalIndexFromName(const CCharString& name) const;   // 0x009AD410
};
class CGameDefinitionManager : public CDefinitionManager { public: static CGameDefinitionManager& __fastcall Get(); };   // 0x0044C6B0
class CPersistContext { public:
    unsigned char _pad00[0x18];
    long Mode;                                          // +0x18
    bool IsSaving() const { return Mode == 1 || Mode == 3; }
    void Transfer_007e39d0(const char* name, long& value, const long& defaultValue);                  // 0x007E39D0
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);    // 0x004109A0 Transfer<CCharString> (NF104 q4610: FableWin.pdb/Ego_r.pdb ??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@ABV1@@Z, a member template)
};
// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCAtmosPlayer stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCAtmosPlayer : public CTCBase  {
public:
    void*  PSoundEmitter;                               // +0x0c CASoundEmitter*
    long   AtmosDefIndex;                               // +0x10
    void OnSerialise(CPersistContext& context, bool);
};

void CTCAtmosPlayer::OnSerialise(CPersistContext& context, bool)
{
    if (context.IsSaving()) {
        CDefString name = CGameDefinitionManager::Get().GetDefNameFromGlobalIndex(AtmosDefIndex);
        context.Transfer_007e39d0("AtmosName", name.m_tablePos, -1);
    } else {
        CCharString name;
        context.Transfer("AtmosName", name, EmptyString());
        AtmosDefIndex = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name);
    }
}
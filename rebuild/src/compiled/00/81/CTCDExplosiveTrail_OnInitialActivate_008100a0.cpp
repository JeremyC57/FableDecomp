// CTCDExplosiveTrail::OnInitialActivate() -- fetch the explosive-trail sub-def from the parent thing's def into PDef
// Leaf: ?OnInitialActivate@CTCDExplosiveTrail@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008100A0, length 44 bytes (+4 int3). CTCDExplosiveTrail vtable 0x01242B4C
// slot 6 (the CTCBase OnInitialActivate slot; manifest label "vfunc_6").
// Callees: CDefClassBase::GetSubDef<CExplosiveTrailDef>(CDefPointer<T>*) const @ 0x00810C80 (manifest label names another
// byte-identical instantiation), and the thing def's virtual slot 1 (`jmp [edx+4]`, the release's destroy as a tail jump).
// Shape: the landed CTCAISummon::OnInitialActivate (0x007FDE70) without the base-hook call: the thing's counted def
// pointer (+0x70) is copied into a local (`test ; inc [esi+4]`, the copy constructor's add-ref) that lives in esi
// through GetSubDef, then its destructor drops the count and destroys on zero.
// Layout: retail offsets -- ComponentTraps is a 4-byte STLport list (+0x1c), ThingsToIgnore a 12-byte vector (+0x20), so
// PDef sits at +0x2c (PDB 56). No engine header for the class, so a local model.
// Name fix (PLAN3 S2_SPLIT26): the callee 0x00810C80 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCExplosiveTrailDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCExplosiveTrailDef@@@@@Z
//   (was the row-local ?GetSubDef@CDefClassBase_Retail@@QBE_NPAV?$CDefPointer@UCExplosiveTrailDef_Retail@@@@@Z). Letters only: the def side takes the shared headers
//   (CDefClassBase's GetSubDef member template, declared with no body here, so this object emits no copy; CDefPointer, whose copy
//   constructor and destructor give the local's add-ref and release; CThingBaseDef behind the thing's +0x70 def pointer), replacing the
//   _Retail def models; the member is the Ego_r CDefPointer<const CExplosiveTrailDef>.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
class CExplosiveTrailDef;

class CThing
{ public:
    unsigned char          _pad_0x00[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;      // +0x70 (Ego_r CThing::PBaseDef)
};

// NF486 class port (2026-11-29, R484-5 via the direct base / R483-1): the base is the shared CTCDriverBase (its engine header under the landed
// define block below, copied from the landed includer 00/77/CTCDExperienceOrb_CTCDExperienceOrb_00779cd0.cpp). CTCDExplosiveTrail stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCDriverBase.h"

class CTCDExplosiveTrail : public CTCDriverBase 
{ public:
    void*   PTarget[2];                             // +0x0c CIntelligentPointer<CThing const>
    long    Timer;                                  // +0x14
    bool    Terminated;                             // +0x18
    void*   ComponentTraps;                         // +0x1c list<pair<CIntelligentPointer<CThing>,long> > (4 bytes)
    void*   ThingsToIgnore[3];                      // +0x20 vector<CIntelligentPointer<CThing> > (12 bytes)
    CDefPointer<const CExplosiveTrailDef> PDef;    // +0x2c
    void OnInitialActivate();
};

void CTCDExplosiveTrail::OnInitialActivate()
{
    CDefPointer<const CThingBaseDef> thingDef(ParentThing->PBaseDef);
    thingDef->GetSubDef(&PDef);
}
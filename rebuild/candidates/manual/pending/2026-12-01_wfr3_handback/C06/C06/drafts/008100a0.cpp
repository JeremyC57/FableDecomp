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
// Naming (wfr3 C06): the def handles are the shared engine/CDefPointer.h CDefPointer<const T> (FABLE_RETAIL_DEF_CLASS_BASE: copy
//   constructor add-ref, destructor `dec [Object+4]; jne`, the virtual destroy as the tail jump) and the sub-def call is the member
//   template declared in engine/CDefClassBase.h (declaration only, CDefClassBase_GetSubDef.h not included: the call stays out of line):
//   ??$GetSubDef@VCExplosiveTrailDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCExplosiveTrailDef@@@@@Z, the target's own self (was the stand-in
//   ?GetSubDef@CDefClassBase_Retail@@QBE_NPAV?$CDefPointer@UCExplosiveTrailDef_Retail@@@@@Z over the row-local CDefClassBase_Retail / CDefPointer /
//   CExplosiveTrailDef_Retail models). The thing's def handle at +0x70 is read as CDefPointer<const CDefClassBase> (the thing stays the row's
//   retail-offset view); CExplosiveTrailDef is only named (forward declaration).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
class CExplosiveTrailDef;

class CThing
{ public:
    unsigned char                    _pad_0x00[0x70];
    CDefPointer<const CDefClassBase> PDef;          // +0x70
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
    CDefPointer<const CExplosiveTrailDef> PDef;     // +0x2c
    void OnInitialActivate();
};

void CTCDExplosiveTrail::OnInitialActivate()
{
    CDefPointer<const CDefClassBase> thingDef(ParentThing->PDef);
    thingDef->GetSubDef(&PDef);
}
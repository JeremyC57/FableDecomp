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
// Verifier probe (C06 verify): the thing is engine/CThing.h (PBaseDef +0x70 CDefPointer<const CThingBaseDef>, read through GetPBaseDef).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
class CExplosiveTrailDef;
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
    CDefPointer<const CThingBaseDef> thingDef(ParentThing->GetPBaseDef());
    thingDef->GetSubDef(&PDef);
}

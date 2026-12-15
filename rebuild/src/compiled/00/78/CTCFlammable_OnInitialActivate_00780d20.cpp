// CTCFlammable::OnInitialActivate() -- fetch the flammable def from the parent's def class (dropping the pointer when there is none), reset the burning state from it, build the fire points and ask for per-frame updates
// Leaf: ?OnInitialActivate@CTCFlammable@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00780D20, length 94 bytes (vtable 0x0126B1A4 slot 6, the CTCBase
// "OnInitialActivate" slot).
// Callees: CDefClassBase::GetSubDef<CFlammableDef>(CDefPointer<..>*) @ 0x007815A0 (on the def class at +0x70 of the parent),
// CTCFlammable::InitFirePoints() @ 0x007808B0 (labelled "CTCAvoidRegion_Initialize"), CThing::SetForceFrameUpdate(bool)
// @ 0x004C7C60, the def's virtual slot 1 (+0x04, Destroy at count zero).
// Layout: PDB CTCFlammable (56 bytes): PDef +0xc, FirePoints +0x10 (vector: PDB 16 bytes, retail 12), then retail
// Burning +0x1c, FireDamageAfterFrame +0x20, FireResistance +0x24, FireStrength +0x28, DamageCaused +0x2c,
// DamagePerPoint +0x30, HasFirePoint +0x31 (PDB +0x20.. +0x35, 4 higher); the def's FireResistance at +0x28.
// Shape: the def pointer's address held in edi for the call and the release; the zero register (ebx) is set right after
// the call and serves the release's null test, both zero stores of `PDef = 0` (release + unconditional store), the byte
// and dword clears; the def re-read after the reset; the stores follow member order.
// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block: the opt-in defines below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCFlammable stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

// Name fix (PLAN3 S2_SPLIT26): the callee 0x007815A0 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCFlammableDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCFlammableDef@@@@@Z
//   (was the row-local ?GetSubDef@CDefClassBase@@QAE_NPAUCFlammableDefPointer@@@Z). Letters only: the def side takes the shared headers
//   (CDefClassBase's GetSubDef member template, declared with no body here, so this object emits no copy; CThingBaseDef behind the
//   thing's +0x70 def pointer; engine/CFlammableDef.h, FireResistance +0x28; CDefPointer, whose inline Reset(0) under
//   FABLE_RETAIL_CDEFPOINTER_RESET is the release plus the unconditional zero store the row's local `operator=(int)` spelled),
//   replacing the row-local CDefPointee / CFlammableDef / CFlammableDefPointer / CDefClassBase models.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CDEFPOINTER_RESET
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CFlammableDef.h"

class CThing { public:
    unsigned char  _pad[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;   // +0x70 (Ego_r CThing::PBaseDef)
    void SetForceFrameUpdate(bool update);       // 0x004C7C60
};

class CTCFlammable : public CTCBase { public:
    CDefPointer<const CFlammableDef> PDef;       // +0x0c
    unsigned char FirePoints[0xc];               // +0x10 vector<NFire::CFirePoint>
    bool          Burning;                       // +0x1c
    long          FireDamageAfterFrame;          // +0x20
    long          FireResistance;                // +0x24
    long          FireStrength;                  // +0x28
    float         DamageCaused;                  // +0x2c
    bool          DamagePerPoint;                // +0x30
    bool          HasFirePoint;                  // +0x31
private:
    void InitFirePoints();                 // 0x007808B0 ?InitFirePoints@CTCFlammable@@AAEXXZ (Ego_r / FableWin.pdb, private; naming wave 20, chunk 686)
public:
    void OnInitialActivate();
};

void CTCFlammable::OnInitialActivate()
{
    if (!ParentThing->PBaseDef->GetSubDef(&PDef))
        PDef.Reset(0);
    Burning = false;
    FireDamageAfterFrame = 0;
    FireResistance = PDef->FireResistance;
    FireStrength = 1;
    DamageCaused = 0.0f;
    DamagePerPoint = false;
    InitFirePoints();
    ParentThing->SetForceFrameUpdate(true);
}
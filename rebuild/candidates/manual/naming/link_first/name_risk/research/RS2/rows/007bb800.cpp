// CTCDrunkenness::CTCDrunkenness(CThing*) -- CTCBase(thing), never sobered, seconds per frame from the frame rate, and a per-creature drunkenness threshold drawn from the drunkenness ability def (0.5 .. 1.5 times its base threshold)
// Leaf: ??0CTCDrunkenness@@QAE@AAVCThing@@@Z
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCDrunkenness@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCDrunkenness@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Naming wave 18: the global stand-in g_FrameRate (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
//
// Retail 0x007BB800, 147 bytes (`ret 4`). Ego_r.pdb `??0CTCDrunkenness@@QAE@AAVCThing@@@Z`. Callees:
// CTCBase::CTCBase(CThing*) @ 0x00686800, CDefClassBase::GetSubDef<CSpecialAbilitiesDrunkennessDef>
// @ 0x007BB920 (manifest name is a byte-twin template), CTCBase::GetPWorldSeed() @ 0x00686DA0
// (manifest "CViewBase::GetDisplayEngine", propagated), GFFloatRandom(float, unsigned long*) @
// 0x004978A0 (`__fastcall`: the seed in ecx, the float on the stack). Globals: 0x01375550 the integer
// frame rate, 0x0126DEA4 1.0f, 0x0122F59C 0.5f. Vtable 0x0126DEB4 = CTCDrunkenness.
// Layout = Ego_r.pdb CTCDrunkenness (0x20): FrameLastUpdatedSobering +0x14, SecondsPerFrame +0x18,
// ThisDrunkennessThreshold +0x1c (Drunk / Drunkenness are left to OnInitialActivate); retail CThing's
// base def pointer object at +0x70; the ability def's base threshold at +0x28.
// Shape: the thing's def comes from an inline by-value getter (null-tested add-ref into edi, GetSubDef,
// null-tested release); the ability def pointer is a named local zeroed in the dead argument slot and
// released by its destructor with no null test (load/dec/store); `1.0f / frameRate` is `fdivr`.
// Name fix (PLAN3 S2_SPLIT26H): the callee 0x007BB920 is Ego_r.pdb / FableWin.pdb
//   ??$GetSubDef@VCDrunkennessDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCDrunkennessDef@@@@@Z (was the row-local
//   ?GetSubDef@CDefClassBase@@QAE_NPAUCDrunkennessDefPointer@@@Z with a same-TU stand-in body over a made-up FindDef callee, on a local def class
//   that called itself CSpecialAbilitiesDrunkennessDef: the home builds the literal "CDrunkennessDef", and Ego_r's CDrunkennessDef has the
//   +0x28 float DrunkennessThresholdMult). The def side moves onto the new shared engine/CDrunkennessDef.h (the inline StatGetTypeName under
//   FABLE_RETAIL_CDRUNKENNESSDEF_TYPENAME_INLINE, FableWin.pdb), CThingBaseDef.h and CDefinitionManager.h, whose visible noinline
//   FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY does the stand-in's job; its pick-any COMDAT is object-identical to the home 0x007BB920's.
//   The landed CThing / CTCBase / CTCDrunkenness models stay, the +0x70 word typed and named as CThing.h's (CDefPointer<const CThingBaseDef> PBaseDef)
//   and the local by-value getter spelt as CThing.h's GetPBaseDef (was the made-up GetDef).
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDRUNKENNESSDEF_TYPENAME_INLINE
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDrunkennessDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;

class CThing { public:
    unsigned char             _pad00[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;              // +0x70
    CDefPointer<const CThingBaseDef> GetPBaseDef() const { return PBaseDef; }   // engine/CThing.h's inline by-value getter
};

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0


class CTCDrunkenness : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
 public:                           // vtable 0x0126DEB4
    bool  Drunk;                                            // +0x0c
    float Drunkenness;                                      // +0x10
    long  FrameLastUpdatedSobering;                         // +0x14
    float SecondsPerFrame;                                  // +0x18
    float ThisDrunkennessThreshold;                         // +0x1c
    CTCDrunkenness(CThing& thing);
};

CTCDrunkenness::CTCDrunkenness(CThing& thing)
    : CTCBase(thing)
    , FrameLastUpdatedSobering(0)
    , SecondsPerFrame(1.0f / CMainGameComponent::GetConstantFPS())
{
    CDefPointer<const CDrunkennessDef> def;
    ParentThing->GetPBaseDef()->GetSubDef(&def);
    float factor = GFFloatRandom(1.0f, GetPWorldSeed()) + 0.5f;
    ThisDrunkennessThreshold = factor * def->DrunkennessThresholdMult;
}
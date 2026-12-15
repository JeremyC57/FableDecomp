// CTCTavernGame::GetBanter() const -- fetch the parent thing's CTavernGameDef through GetSubDef, read its Banter (+0x28), release the def by hand and return the value
// Leaf: ?GetBanter@CTCTavernGame@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005ea3c0, 52 bytes, thiscall, plain `ret`.
// Identity (proven): Ego_r.pdb ?GetBanter@CTCTavernGame@@QBEJXZ (bound QAE by the landed caller CAIStateGroup_GameMaster::OfferPlayerAGame 0x0094CE60); GetSubDef<CTavernGameDef> callee; field +0x28 (descriptive member name).
// Callees: CDefClassBase::GetSubDef<CTavernGameDef>(CDefPointer<const CTavernGameDef>*) const 0x005ED4A0 (Ego_r.pdb template member); the def's
//   Destroy() (vtable slot 1) on the last release.
// Layout: engine/CTCBase.h (ParentThing +0x04); retail CThing holds its definition pointer at +0x70 (as the landed
//   CTCStockItem::OnCreate 0x007F4E80; the Ego_r.pdb CThing layout differs there).
// Shape (family L018): the def pointer is zeroed after its address is pushed, the field is read before the hand-written
//   release (load / dec / store count, Destroy at zero, no null test) -- the landed 0x007F4F40 idiom.
// Copy fix (PLAN3 S2_FC1, family (c)): HEAD's same-TU stand-in body defined the PDB-named pick-any COMDAT
//   ??$GetSubDef@VCTavernGameDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z with fake bytes (11 B), referenced by the graded call (the home 0x005ED4A0 precedes this
//   object in catalog order, so the link keeps the home's copy; an open copy defect of the 2026-12-15 ruling). The def side moves onto the shared engine/CTavernGameDef.h (its inline
//   StatGetTypeName), CThingBaseDef.h and CDefinitionManager.h, whose visible noinline FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY is the real body:
//   the copy is object-identical to the home's. The def is read through the shared CDefPointer, whose destructor is the hand release.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#include "fable_string.h"
#include "engine/CTCBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTavernGameDef.h"
#include "engine/CDefinitionManager.h"
class CThing {                                             // Layout: retail definition pointer at +0x70
public:
    unsigned char _pad00[0x70];
    CDefPointer<const CThingBaseDef> PDef;                // +0x70 (CThing.h's PBaseDef member type)
};
class CTCTavernGame : public CTCBase {
public:
    long GetBanter() const;
};
long CTCTavernGame::GetBanter() const
{
    CDefPointer<const CTavernGameDef> def;
    ParentThing->PDef->GetSubDef(&def);
    return def->Banter;
}
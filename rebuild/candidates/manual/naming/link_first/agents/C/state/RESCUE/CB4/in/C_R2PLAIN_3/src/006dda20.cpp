// CTCTrophy::OnCreate() -- fetches the trophy def from the owner's def, empties the available-witness list, and makes the trophy mountable unless the def is a fake trophy
// Leaf: ?OnCreate@CTCTrophy@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006DDA20, length 43 bytes.
// Callees: CDefClassBase::GetSubDef<CTrophyDef>(CDefPointer<const CTrophyDef>*) @ 0x005DA300 (on the owner thing's def
// at +0x70; the manifest template argument "CAICreatureWillPowerIndicatorDef" is propagated), std::list<
// CIntelligentPointer<CThingAICreature> >::clear() @ 0x00510D40 (manifest "CGuiControlTreePane::SortTreeRecursively"
// is propagated; the body is the VC6-era list clear: destroy + free each node, relink the sentinel).
// Shape: &PDef stays in edi across both calls and its Object is re-read; `test al,al ; sete dl` is the bool `!FakeTrophy`.
// Layout: Ego_r.pdb CTCTrophy with the retail one-pointer std::list (PDB 12 bytes -> 4): PDef +0x0C,
// AvailableWitnesses +0x34, WitnessesAchieved +0x38, the Waiting* flags +0x3C, IsGlobalTC +0x40,
// CurrentInstructionsPage +0x44, Mountable +0x48. CTrophyDef (PDB): EvilTrophy +0x34, FakeTrophy +0x35 (engine/CTrophyDef.h, retail branch).
// Naming (wfr3 C26): the sub-def call is the member template declared in engine/CDefClassBase.h (declaration only;
//   CDefClassBase_GetSubDef.h is not included, so the call stays out of line) on the shared engine/CDefPointer.h handle:
//   ??$GetSubDef@VCTrophyDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTrophyDef@@@@@Z, the target's own self (was the stand-in
//   ?GetSubDef@CDefClassBase@@QAE_NPAUCDefPointerTrophyDef@@@Z over row-local CDefClassBase / CDefPointerTrophyDef / CTrophyDef models).
//   CTrophyDef comes from engine/CTrophyDef.h (retail branch FABLE_RETAIL_CTROPHYDEF: EvilTrophy +0x34, FakeTrophy +0x35, as the
//   row-local model had them). The parent thing is the engine/CThing.h thing (no row-local CThing view): its def is read in
//   place through PeekBaseDef() (+0x70, inline: `return *PBaseDef;`).
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTROPHYDEF
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTrophyDef.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"

class CThingAICreature;
template <> void std::_List_base<CIntelligentPointer<CThingAICreature>, std::allocator<CIntelligentPointer<CThingAICreature> > >::clear();   // 0x00510D40
typedef std::_List_base<CIntelligentPointer<CThingAICreature>, std::allocator<CIntelligentPointer<CThingAICreature> > > CWitnessList;

// NF486 class port (2026-11-29, route B-nobase / R483-1, R484-5): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCTrophy stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCTrophy : public CTCBase  { public:
    CDefPointer<const CTrophyDef> PDef;     // +0x0C
    unsigned char        _pad_0x10[0x24];   // +0x10 NonMinigameDeedHandle .. FrameForNextGainedWitnessSound
    CWitnessList         AvailableWitnesses;   // +0x34
    CWitnessList         WitnessesAchieved;    // +0x38
    bool                 WaitingForConfirmation;   // +0x3C
    bool                 WaitingForScore;
    bool                 WaitingForTerminate;
    bool                 WaitingForNextInstructionsPage;
    bool                 IsGlobalTC;        // +0x40
    long                 CurrentInstructionsPage;   // +0x44
    bool                 Mountable;         // +0x48
    void OnCreate();
};

void CTCTrophy::OnCreate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
    AvailableWitnesses.clear();
    Mountable = !PDef->FakeTrophy;
}

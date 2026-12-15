// CTCCreatureModeManager::SetupDefaultMode() -- add the default creature mode named by the thing's CCreatureModeDef sub-def
// Leaf: ?SetupDefaultMode@CTCCreatureModeManager@@AAEXXZ
// into edi right after GetSubDef, this in ebx); the lane also keeps this in edi and splits the release into dec/reload/test.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073AF60, length 95 bytes (+1 int3).
// Callees: CDefClassBase::GetSubDef<CCreatureModeDef>(CDefPointer<CCreatureModeDef>*) @ 0x0073DBE0 (bool, out-parameter;
// manifest label names another instantiation), CTCCreatureModeManager::AddMode(long) @ 0x0073AE10; the def releases are
// the pointee's virtual slot 1.
// Shape: the thing's base def (CThing +0x70 = PBaseDef; PDB +0x80) is copied into a local CDefPointer (add-ref `inc [esi+4]`),
// the sub-def pointer local is zero-constructed before the null test, and DefaultCreatureMode (+0x28, PDB name) is passed
// on. The sub-def release is `dec [edi+4] ; jne ; call [vt+4]`; the base-def release sits inside the non-null arm with no
// second null test (the null path skips both destructors by constant propagation).
// Name fix (PLAN3 S2_SPLIT26D): the callee 0x0073DBE0 is Ego_r.pdb / FableWin.pdb
//   ??$GetSubDef@VCCreatureModeDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureModeDef@@@@@Z (was the row-local member template ??$GetSubDef@VCCreatureModeDef@@@CThingBaseDef@@QBE_NPAV?$CDefPointer@VCCreatureModeDef@@@@@Z with a
//   same-TU stand-in body over a made-up FindDef_s7r_0 / ReleaseDef_s7 callee). The def side moves onto the shared engine/CCreatureModeDef.h (the inline
//   StatGetTypeName under FABLE_RETAIL_CCREATUREMODEDEF_TYPENAME_INLINE, FableWin.pdb), CThingBaseDef.h and CDefinitionManager.h, whose visible
//   noinline FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY does the stand-in's job (the out slot does not escape); its pick-any COMDAT is
//   object-identical to the home 0x0073DBE0's. The CThing / CTCCreatureModeManager models stay as landed, with the +0x70 word typed
//   CDefPointer<const CThingBaseDef> (CThing.h's member type).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CCREATUREMODEDEF_TYPENAME_INLINE
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureModeDef.h"
#include "engine/CDefinitionManager.h"

class CThing { public:
    unsigned char _pad00[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;   // +0x70
};

class CTCCreatureModeManager { public:
    void* __vftable;                        // +0x00 (CTCBase)
    CThing* ParentThing;                    // +0x04
    bool ToBeRemoved;                       // +0x08
    bool IsInGlobalUpdateTCs;               // +0x09
private:
    void SetupDefaultMode();                // private (AAE): Ego_r + FableWin; respelled at the chunk 710 landing
public:
    bool AddMode(unsigned long);   // 0x0073AE10
};

void CTCCreatureModeManager::SetupDefaultMode()
{
    CDefPointer<const CThingBaseDef> thingDef(ParentThing->PBaseDef);
    CDefPointer<const CCreatureModeDef> modeDef;
    if (thingDef.Get()) {
        if (thingDef->GetSubDef(&modeDef))
            AddMode(modeDef->DefaultCreatureMode);
    }
}
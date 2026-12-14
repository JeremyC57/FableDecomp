// COpinionReactionManager::ClearOpinionSource(CThing* thing, bool popOneDef) -- drop the thing's opinion-source component (or, when popOneDef, pop its newest source def and drop the component only once no def is left); a thing that was the exclusive opinion source stops being it
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007008C0, length 122 bytes (padded to 128).
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020, CTCOpinionSource::PopCurrentSourceDef @ 0x00771510
//          (manifest "CTCCameraPointScriptedSpline::EditCycleNextKeyCamera" is wrong: it pops the def stack at +0xc/+0x10),
//          CThing::RemoveTC(long) @ 0x004C9840, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90.
// Layout: the exclusive opinion source is a CIntelligentPointer at +0x714 (as in the landed 0x00894E60 caller); the
// opinion source keeps its def stack as a vector {first +0xc, last +0x10}.
// Shape: HasTC test then an inline pointer-returning GetTC into a named local (`mov esi,[eax+4]`); the RemoveTC
// call is shared by the "not popping" and the "stack now empty" paths (`!popOneDef || (pop, empty)`).
// Name fix (agentNF23): SetPItem takes the PDB CBaseObject* (Ego_r.pdb / FableWin.pdb ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z, 0x00A01B90); the argument is cast to CBaseObject* as CIntelligentPointer<T>::SetPointer does.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007008c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ClearOpinionSource@COpinionReactionManager@@QAEXAAVCThing@@_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_OPINION_SOURCE_POP_PASS33
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"

void COpinionReactionManager::ClearOpinionSource(CThing& thing, bool popOneDef)
{
    if (thing.HasTC(TCI_OPINION_SOURCE)) {
        CTCOpinionSource& source = static_cast<CTCOpinionSource&>(thing.GetTC(TCI_OPINION_SOURCE));
        if (!popOneDef || (source.PopCurrentSourceDef(), source.IsClearOfDefs()))
            thing.RemoveTC(TCI_OPINION_SOURCE);
    }
    if (&thing == PThingOpinionSource.Get())
        PThingOpinionSource.Set(0);
}

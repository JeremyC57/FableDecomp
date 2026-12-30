// CTCCreatureGenerator::AddCreatureTriggerer(CThingCreatureBase& thing) -- add the creature to the generator's triggerer list unless it is already there
// Leaf: ?AddCreatureTriggerer@CTCCreatureGenerator@@QAEXAAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074AC80, 96 bytes, `ret 4`.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90 / ~CBaseIntelligentPointer
//   @ 0x00A01C10 (the CIntelligentPointer<CThingCreatureBase> temporary, vtable 0x0123E7D8 whose RTTI is
//   `.?AV?$CIntelligentPointer@VCThingCreatureBase@@@@`), STLport __find(first, last, val, random_access_iterator_tag) @
//   0x0074CEE0 (__fastcall, out of line), vector::push_back @ 0x0074DA40.
// Layout: CreatureTriggerers (vector<CIntelligentPointer<CThingCreatureBase> >) at +0x1C in retail (begin +0x1C, end +0x20).
// Shape: `CIntelligentPointer<CThingCreatureBase> creature(&thing); it = find(begin, end, creature); if (it == CreatureTriggerers.end())
//   CreatureTriggerers.push_back(creature);` -- the find result must be NAMED: with `find(...) == end()` VC7.1 evaluates the right-hand
//   end() first and compares against the pre-call value, retail re-reads +0x20 after the call. STLport's find passes an
//   empty random_access_iterator_tag temporary (user empty ctor, else a zero byte store) homed in the dead `thing` slot.
//
// Naming (NF446, 2026-11-25): self respelt from ?AddShopper@CTCShop@@QAEXPAVCThingCreatureBase@@@Z (catalog CTCShop::AddShopper; the old Label
//   line was wrong). Evidence: both PDB name sets (Ego_r 0x0075D330, FableWin 0x02519100 ?AddCreatureTriggerer@CTCCreatureGenerator@@QAEXAAVCThingCreatureBase@@@Z);
//   FableWin's /Od CGameScriptInterface::CreatureGeneratorAddTriggerer calls it, and retail 0x0089EC60 calls 0x0074AC80 there (the only other retail
//   caller, 0x0074C20A, sits in CTCCreatureGenerator::FrameUpdate); the address sits in the CTCCreatureGenerator TU (0x0074AB00 .. 0x0074ACE0
//   UpdateUndead) next to its twin RemoveCreatureTriggerer 0x0074A1E0; the body pushes into +0x1C = CTCCreatureGenerator::CreatureTriggerers
//   (engine/CTCCreatureGenerator.h asserts +0x1c). The real CTCShop::AddShopper is 0x00773DC0 (Ego_r 0x00782450 / FableWin 0x02619DC0).
// Layout: engine/CTCCreatureGenerator.h with CreatureTriggerers typed as Ego_r.pdb names it, the shared pointer and STLport headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH                      // 0x0074CEE0, declared only
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE                // 0x0074DA40
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CTCCREATUREGENERATOR_SCRIPTTRIGGERERS
#define FABLE_RETAIL_CTCCREATUREGENERATOR_UNDEAD
#define FABLE_RETAIL_CTCCREATUREGENERATOR_TRIGGERERS
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CArray.h"
#include "engine/CDefIndex.h"
#include "engine/CTCCreatureGenerator.h"
#include "stlport/fable_algorithm.h"

void CTCCreatureGenerator::AddCreatureTriggerer(CThingCreatureBase& thing)
{
    CIntelligentPointer<CThingCreatureBase> creature(&thing);
    std::vector<CIntelligentPointer<CThingCreatureBase> >::iterator it = std::find(CreatureTriggerers.begin(), CreatureTriggerers.end(), creature);
    if (it == CreatureTriggerers.end())
        CreatureTriggerers.push_back(creature);
}

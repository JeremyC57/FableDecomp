// CGameScriptInterface::CreatureGeneratorSetFamily(const CScriptThing& thing, const CCharString& family_name) const -- give a live creature generator a one-family list: look the family name up in the definition manager and, when the thing has a creature generator component, replace its family list with that one index
// Leaf: ?CreatureGeneratorSetFamily@CGameScriptInterface@@UBEXABVCScriptThing@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008A9020, 216 bytes, `ret 8` (vtable slot 546 of CGameScriptInterface).
// Identity: Ego_r.pdb / FableWin.pdb ?CreatureGeneratorSetFamily@CGameScriptInterface@@UBEXABVCScriptThing@@ABVCCharString@@@Z (public
//   virtual). FableWin 0x02AA1290 makes the calls in retail's order: IsAlive / GetPThing (slots 75 / 11), IS_THING_ALIVE (expanded in retail:
//   the +0x91 dead bit), GetDefGlobalIndexFromName 0x009AD410, GetPThing, GetTC<CTCCreatureGenerator> (expanded: interface 61 bit test,
//   LowerBound 0x0040F020), CArray<CDefIndex>() / CDefIndex(long) / push_back 0x007CA160, SetCreatureGeneratorFamilies (expanded: the
//   vector<CDefIndex>::operator= 0x004E24BA on CreatureFamilies +0x0C), ~CArray<CDefIndex> (expanded: _free 0x00BFEA14).
// NF564 (2026-12-01, F562-11): onto the shared headers (engine/CGameScriptInterface.h FABLE_RETAIL_NSCRIPT, CScriptThing.h, CThing.h,
//   CTCCreatureGenerator.h CTCCREATUREGENERATOR_UNDEAD + CREATOR_UPDATE_PASS29, CArray.h, CDefIndex.h) on the define set of the landed
//   CArray<CDefIndex> user 0x007C99F0 (CTCCreatureGeneratorCreator::FrameUpdate); leaf raw-equal to HEAD (216 bytes), 0 of 64 instructions
//   differ from retail. Was the row-local ?CreatureGeneratorSetFamily@CGameScriptInterfaceMethods@@QBEXABUScriptMethods@@ABVCCharString@@@Z
//   on a ScriptMethods / CThingNative / IndexVector model; the callee stand-ins ?PushBack@IndexVector@@ (0x007CA160) and
//   ??4IndexVector@@ (0x004E24BA) are now the PDB / std spellings ?push_back@?$CArray@VCDefIndex@@@@QAEXABVCDefIndex@@@Z and
//   ??4?$vector@VCDefIndex@@V?$allocator@VCDefIndex@@@std@@@std@@QAEAAV01@ABV01@@Z (both selves already). FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
//   (as 0x007CA160) keeps the vector<CDefIndex>::_M_insert_overflow copy out of this object (retail 0x004E8C1A is its own body).
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CREATOR_UPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_GETSERIALISATIONSECTIONNAME
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGMARKER_CREATE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GET
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_LEVELPERSISTENCE
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ISCREATUREGENERATIONENABLEDFORGROUP
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF346: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_CCREATUREDEF_RESPAWNWAIT
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGAICREATUREINIT_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR_AT_INLINE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CTCSHAPEMANAGER
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CTCCREATUREGENERATOR_UNDEAD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/ThingAlive.h"
#include "engine/CArray.h"
#include "engine/CDefIndex.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CCreatureGenerationFamilyDef.h"
#include "engine/CTCShapeManager.h"
#include "engine/CTCCreatureGenerator.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCCreatureGeneratorCreator.h"
#include "engine/CGlobalDef.h"
#include "engine/CDefString.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CThingMarker.h"
#include "engine/CThingObject.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::CreatureGeneratorSetFamily(const CScriptThing& thing, const CCharString& family_name) const
{
    if (thing.IsAlive()) {
        CThing* pthing = thing.GetPThing();
        if (IS_THING_ALIVE(pthing)) {
            long index = DefinitionManager->GetDefGlobalIndexFromName(family_name);
            if (index > 0) {
                CTCCreatureGenerator* ptc_generator;
                if (thing.GetPThing()->GetTC(&ptc_generator)) {
                    CArray<CDefIndex> families;
                    families.push_back(CDefIndex(index));
                    ptc_generator->SetCreatureGeneratorFamilies(families);
                }
            }
        }
    }
}

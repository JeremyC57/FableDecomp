// Leaf: ?Alloc@CM_RestartMarker@CQ_OakValeBanditRaidScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: expand the actor release and the empty vector during initial waits.
// The interrupted exits and final vector cleanup retain their out-of-line calls.
// The two labels model the common cleanup after the wide-screen pause guard.
// The script's empty TRetVoid::Return operation is expressed as a plain return.
#define FABLE_RETAIL_RESTART_MARKER_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE
#include "engine/CRGBColour.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "engine/EMusicSetType.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CCountedPointer.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "engine/CWideScreenMagicPauseEntities.h"
template<> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map();
#include "engine/CQ_SunnyvaleMasterData.h"
template std::vector<CScriptThing>::vector(const std::allocator<CScriptThing>&);
template std::vector<CScriptThing>::~vector();
#include "engine/CQ_OakValeBanditRaidScript.h"

// Fidelity: scaffolding, not retail. Take the address of the actual entity factory.
namespace {
typedef NScript::CQ_OakValeBanditRaidScript Quest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Quest&, CScriptDataBase*, const CScriptThing&);
Factory RestartFactory()
{
    return &Quest::CM_RestartMarker::Alloc;
}
}

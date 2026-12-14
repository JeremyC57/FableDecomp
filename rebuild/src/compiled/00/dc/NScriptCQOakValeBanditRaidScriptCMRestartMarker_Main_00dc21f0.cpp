// NScript::CQ_OakValeBanditRaidScript::CM_RestartMarker::Main() -- bandit-raid restart marker: forever, wait for the parent's restart flag, take the hero under
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
//   scripted control, start a paused movie sequence, fade out and in, and play CS_BANDITRAID_GATEOPEN (or _NONE when the
//   parent cannot populate the level); then clear the parent's flags
// Shape: the vector<CScriptThing> local sits at the top of a block spanning the whole iteration body (frame slot +0x1c),
//   modelled with the landed RescuedBandit 0x00D91740 recipe: an INLINE destructor body (destroy range + free), so VC7.1
//   knows the destructor never writes the three pointers and hoists the zero-init above the loop (retail: once, in the
//   prologue) and folds the destructor away at the wait-loop exits where the vector is still known-zero; the out-of-line
//   copy 0x008AC970 is forced with `#pragma inline_depth(0)` at the late exits and over the block's last statements (the
//   loop-end destructor). CRGBColour carries an inline copy constructor so the by-value FadeScreenOut argument is built in
//   its argument slot (`push ecx ; mov eax,esp ; mov [eax+2],bl ...`) instead of a frame temporary.
// Retail: Fable.exe @ 0x00DC21F0, 752 bytes, plain `ret`.
// Model: the landed-in-chunk CMK_GHC_HERO3::Main 0x00D29DB0 classes; handle ctor inline here, operator= 0x008ABD10,
//   movie implicit dtor out of line 0x006E7B80 at the early exits, PopulateLevel 0x00DC0300, vector<CScriptThing>
//   dtor 0x008AC970.
// Naming wave 35: identity reg 00dbf69b "M_RestartMarker" in 00dbf2d0; Alloc 00dc0090; vtable 012d9f80 slot 1; PDB ?Main@CM_RestartMarker@CQ_OakValeBanditRaidScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CM_RestartMarker::Main (wave3/labels_alloc.tsv); PDB ?Main@CM_RestartMarker@CQ_OakValeBanditRaidScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CM_RestartMarker@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
//   Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   The members above are the parent fields Main reads (Flag4a, RestartRequested, Flag60) and the
//   parent call it makes (PopulateLevel); the nested entity class follows.
//   
//   
//   
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00dc21f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Main@CM_RestartMarker@CQ_OakValeBanditRaidScript@NScript@@EAEXXZ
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

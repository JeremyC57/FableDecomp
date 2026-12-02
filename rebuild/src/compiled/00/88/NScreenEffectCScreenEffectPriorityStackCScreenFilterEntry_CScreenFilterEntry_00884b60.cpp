// NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::~CScreenFilterEntry() -- the screen-filter stack entry's virtual destructor:
// stores the CScreenFilterEntry vptr, clears and frees the `reset` map (_Rb_tree::_M_erase 0x008834F0 on the root, then the header node
// through _free), stores the CStackEntry vptr.
// Leaf: ??1CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@UAE@XZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00884B60, 83 bytes, thiscall. Name: FableWin.pdb 0x02A59110 (one PDB set).
// Port (wfm4 SFX, 2026-12-01; GOTCHAS nf86 / nf88, the NF93 qualified-destructor form of 0x0072D990): the body is the header's in-class
//   `virtual ~CScreenFilterEntry() {}` (engine/NScreenEffect_CScreenEffectPriorityStack.h, INSERT_FILTER_PASS30 branch), so this object
//   emits it as the same pick-any COMDAT every includer emits (0x00881C90 InsertScreenFilterEntry). It was an out-of-line definition
//   under the owner opt-in FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_SCREENFILTER_DTOR_OWNER_PASS30, a NoDuplicates COMDAT that a
//   pick-any copy in an includer would clash with at link (LNK2005).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BYPASSCOLORFILTER
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_SCREENFILTERENTRY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_INSERT_FILTER_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"


namespace {
// Fidelity: scaffolding, not retail: a non-virtual (qualified) call of the header's inline destructor, which VC7.1 does not expand in
// place, so this object emits the destructor out of line as a pick-any COMDAT (retail's 0x00884B60). Internal to this TU; never called.
void ReferenceScreenFilterEntryDestructor(NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry& entry)
{
    entry.NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::~CScreenFilterEntry();
}
}

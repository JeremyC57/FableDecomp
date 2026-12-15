// Leaf: ?Process@CScreenEffectPriorityStack@NScreenEffect@@QAEXXZ
// NScreenEffect::CScreenEffectPriorityStack::Process() -- run the radial blur, displacement and screen filter priority stacks, each through its own custom-process callback object
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00880E50, length 98 bytes (+14 int3 padding). Name: Ego_r.pdb 0x008C2D60 / FableWin.pdb
//   0x02A59D20 (Screen_Effect_Priority_Stack.obj); caller CEnvironmentSpellEffectInterpolator::FrameUpdate 0x006B8640.
// Callees: the three private Process<list<...> > member-template instances (PDB spellings, PLAN3 G08; this row used to bind a row-local
//   nested `list` template, public, as `??$Process@U?$list@U..@CScreenEffectPriorityStack@..@@QAEX..`): 0x00883530 (radial blur stacks,
//   +0x04), 0x00883640 (displacement, +0x6C), 0x00883750 (screen filter, +0x94). Callback objects CRadialBlurProcess (vtable 0x0127803C),
//   CDisplacementProcess (0x01278014), CScreenFilterProcess (0x01278028), each {vptr, TheStack} constructed inline from `this`.
// Layout: engine/NScreenEffect_CScreenEffectPriorityStack.h FULL (STLport list stacks) + FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_PROCESS_TEMPLATE
//   (the process classes in the retail virtual order: ResetToDefault, OnErase, Process; the HEAD model named slot 2 `Unused`).
// Shape: three named callback locals in declaration order (frame +4, +0xC, +0x14); vptr and owner store after the two pushes; their
//   inline virtual destructors leave no code.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_CURRENTPARAMS
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_PROCESS_TEMPLATE
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CEnvironmentSpellEffectInterface.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"

void NScreenEffect::CScreenEffectPriorityStack::Process()
{
    CRadialBlurProcess radialBlurProcess(this);
    Process(RadialParamStack, &radialBlurProcess);
    CDisplacementProcess displacementProcess(this);
    Process(DisplacementParamStack, &displacementProcess);
    CScreenFilterProcess screenFilterProcess(this);
    Process(ScreenFilterParamStack, &screenFilterProcess);
}

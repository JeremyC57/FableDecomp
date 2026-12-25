// NEnvironmentInternal::CEnvironmentThemePriorityStack * std::__uninitialized_fill_n<NEnvironmentInternal::CEnvironmentThemePriorityStack *, unsigned int, NEnvironmentInternal::CEnvironmentThemePriorityStack>(NEnvironmentInternal::CEnvironmentThemePriorityStack *, unsigned int, NEnvironmentInternal::C
// Leaf: ??$__uninitialized_fill_n@PAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@IV12@@std@@YIPAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6E40, oracle length 42 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#include <new>
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACK_COPY_DECL
#include "engine/CEnvironmentThemePriorityStack.h"

namespace std {
typedef NEnvironmentInternal::CEnvironmentThemePriorityStack TStack;
template TStack* __fastcall __uninitialized_fill_n(TStack*, unsigned int, const TStack&, const __false_type&);
}

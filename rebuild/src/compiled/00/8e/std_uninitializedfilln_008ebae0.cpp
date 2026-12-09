// std::__uninitialized_fill_n(CHoverState* first, unsigned int n, const CHoverState& x, const __false_type&) -- copy-construct n copies of a hover state into raw storage at first and return first + n
// Leaf: ??$__uninitialized_fill_n@PAVCHoverState@CModeHoverBase@NCreatureMode@@IV123@@std@@YIPAVCHoverState@CModeHoverBase@NCreatureMode@@PAV123@IABV123@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x008EBAE0, 76 bytes, `ret 8`: __fastcall (first ecx, n edx; x and the empty tag by reference on the stack), returning the end pointer in eax.
//   Only call site 0x008EC12D, in vector<CHoverState>::_M_insert_overflow 0x008EC070.
// Name (DEF66, 2026-12-09, PRIORITY beh71 rest): the STLport helper instantiated for the nested NCreatureMode::CModeHoverBase::CHoverState (Ego_r.pdb class key; the
//   landed caller 0x008EC070 binds this spelling here, and the sister 0x008EBA90 __uninitialized_copy carries the same element spelling). Descriptive-by-library:
//   both PDBs are Dinkumware builds. Was ??$__uninitialized_fill_n@PAUCHoverState@NCreatureMode@@IU12@@std@@...ABU__false_type@@@Z over a row-local struct CHoverState
//   placed directly in NCreatureMode and a global __false_type.
// Header port: engine/NCreatureMode_CModeHoverBase.h and the explicit instantiation of stlport/fable_containers.h's __fastcall template.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"

template NCreatureMode::CModeHoverBase::CHoverState* __fastcall std::__uninitialized_fill_n<NCreatureMode::CModeHoverBase::CHoverState*, unsigned int, NCreatureMode::CModeHoverBase::CHoverState>(NCreatureMode::CModeHoverBase::CHoverState*, unsigned int, const NCreatureMode::CModeHoverBase::CHoverState&, const std::__false_type&);

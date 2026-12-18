// NUISystem::CDraggableInto::Initialise() -- the CDraggableInto override: forwards to NUISystem::CHoverable::Initialise (0x0055B880), compiled as a tail call
// Leaf: ?Initialise@CDraggableInto@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00558D80, 5 bytes (`jmp rel32` to 0x0055B880). Virtual slot 43 of the NUISystem::CDraggableInto vtable 0x0124B2D4; the base body
//   0x0055B880 is slot 43 of the NUISystem::CHoverable vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?Initialise@CDraggableInto@NUISystem@@UAEXXZ; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0055b880.
#define FABLE_RETAIL_NUISYSTEM_CDRAGGABLEINTO_FORWARDS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NUISYSTEM_CDRAGGABLEINTO_GETDATAFROMDEF
#include "engine/NUISystem_CDraggableInto.h"

void NUISystem::CDraggableInto::Initialise()
{
    NUISystem::CHoverable::Initialise();
}

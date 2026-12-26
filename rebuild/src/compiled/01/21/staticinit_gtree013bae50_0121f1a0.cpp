// `dynamic initializer for 'CTCAIScratchpad::GossipVillages'' (0x013BAE50) -- builds the empty STLport map (header node from malloc); registers the exit destructor 0x01229D00 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121F1A0, 60 bytes.
// Name: Ego_r.pdb tc_ai_scratchpad.obj and FableWin.pdb have `dynamic initializer for 'CTCAIScratchpad::GossipVillages''; second source: the landed 0x008AA1B0 reads it (kit E4_STATICS_1).
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_MAPS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

std::map<CCharString, std::vector<CCharString> > CTCAIScratchpad::GossipVillages;   // 0x013BAE50

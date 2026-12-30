// std::pair<const unsigned __int64, CGroupMemberData> copy constructor: copies the 64-bit key and the member data
// Leaf: ??0?$pair@$$CB_KVCGroupMemberData@@@std@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00812840, length 79 bytes (+ int3 padding), thiscall `ret 4`, returns this.
//          CBaseIntelligentPointer::SetPItem @ 0x00A01B90; CIntelligentPointer vtable 0x01264BAC.
// Instantiated for the map value_type. The key
// moves as two words, then CGroupMemberData's implicit copy constructor inlines through re-based pointers (esi =
// &this->second, ebx = &p.second): the CIntelligentPointer copy constructor (base ctor, vtable store,
// SetPItem(other.GetPItem())), the flag byte (+8) and two words (+0xC, +0x10).
// The sibling 0x008132D0 is a byte-identical instantiation. CGroupMemberData member names are descriptive.
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00564B20 of the same function)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#include "engine/CTCCreatureGroup.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::pair<unsigned __int64 const, CGroupMemberData>::pair(std::pair<unsigned __int64 const, CGroupMemberData> const&);

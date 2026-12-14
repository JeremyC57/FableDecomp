// Leaf: ?IsKeyEqual@CVtable_012b3b10@@UBEHPBX0@Z
// Flags: /O2 /Oy /W3
// Descriptive: sound event list 012b3b10, slot 2. Item fields are named by position.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"

class CUnprovenKey_00c24760 {
public:
    unsigned long Data[4];
};
bool __fastcall operator==(const CUnprovenKey_00c24760&, const CUnprovenKey_00c24760&);
bool __fastcall operator<(const CUnprovenKey_00c24760&, const CUnprovenKey_00c24760&);

class CUnprovenListItem_012b39b8 {
public:
    unsigned char Unrecovered[0x14];
    unsigned long Field14;
    CUnprovenKey_00c24760 Key;
};

int CVtable_012b3b10::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const CUnprovenKey_00c24760*>(key) == static_cast<const CUnprovenListItem_012b39b8*>(item)->Key;
}

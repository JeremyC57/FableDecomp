// CVillagePeopleDef::Copy(const CDefClassBase* other) -- copy every member of another CVillagePeopleDef: `*this = *(const CVillagePeopleDef*)other;`
// Leaf: ?Copy@CVillagePeopleDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045473A, 5 bytes: a thiscall tail call, `jmp` to CVillagePeopleDef::operator= 0x0045473F.
// Name: Ego_r.pdb and FableWin.pdb. Slot 19 of the class table 0x01232C4C (at 0x01232C98).
#define FABLE_RETAIL_CREATE_VILLAGER_PASS27
#define FABLE_RETAIL_CVILLAGEPEOPLEDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CVILLAGEPEOPLEDEF_ASSIGN_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CVillagePeopleDef.h"

void CVillagePeopleDef::Copy(const CDefClassBase* other)
{
    *this = *(const CVillagePeopleDef*)other;
}

// CTCSearchableContainer::CTCSearchableContainer(CThing& thing) -- a container that rewards the hero, with no searches left
// Leaf: ??0CTCSearchableContainer@@QAE@AAVCThing@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E48A7, 28 bytes.
// Name: FableWin.pdb and Ego_d.pdb.
// Class table: 0x012431F4.
// Unit: the file also has 0x004E48DA, 0x004E3C6E, as in Fable.exe.
// Compiled with /Gr: Fable.exe calls STLport's __destroy_aux 0x004DD782 in the destructor of the list of items 0x004E34B2 with arguments in ecx and edx; STLport gives this function no calling convention.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCSearchableContainer.h"
#pragma optimize("s", on)

CTCSearchableContainer::CTCSearchableContainer(CThing& thing)
    : CTCContainerRewardHero(thing), NumberOfSearchesRemaining(0)
{
}

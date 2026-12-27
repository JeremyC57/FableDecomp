// CTCCreatureItemLevitationHero::GetLeafType() const -- which kind of levitation this is
// Leaf: ?GetLeafType@CTCCreatureItemLevitationHero@@UBE?AW4ELevitationLeaves@CTCCreatureItemLevitationBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE76A, 3 bytes, slot 28 of the class table 0x0124167C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCCreatureItemLevitationHero.h"
#pragma optimize("s", on)

CTCCreatureItemLevitationBase::ELevitationLeaves CTCCreatureItemLevitationHero::GetLeafType() const
{
    return LEVITATION_HERO_PICK_UP_FEED_BACK;
}

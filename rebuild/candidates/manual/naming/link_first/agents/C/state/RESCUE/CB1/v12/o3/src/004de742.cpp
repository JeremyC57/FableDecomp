// CTCCreatureItemLevitationHero::CTCCreatureItemLevitationHero(CThing&) -- the component of a thing
// Leaf: ??0CTCCreatureItemLevitationHero@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE742, 24 bytes, `ret 4`, compiled for size. Class table: 0x0124167C (RTTI .?AVCTCCreatureItemLevitationHero@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCCreatureItemLevitationBase::CTCCreatureItemLevitationBase 0x004DE6B6. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCCreatureItemLevitationHero.h"

CTCCreatureItemLevitationHero::CTCCreatureItemLevitationHero(CThing& thing)
    : CTCCreatureItemLevitationBase(thing)
{
}

// std::pair<const long, CCharString>::pair(const std::pair<long, CCharString>&) -- STLport's converting copy (stl/_pair.h): the number, then the string
// Leaf: ??$?0JVCCharString@@@?$pair@$$CBJVCCharString@@@std@@QAE@ABU?$pair@JVCCharString@@@1@@Z
// Retail: Fable.exe @ 0x006951A0, 29 bytes, `ret 4`.
// Name: its only caller, CCreatureActionBase::UpdateActionAnimation 0x00694890 (landed; call at 0x00694AB1), binds this spelling.
// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"

template std::pair<const long, CCharString>::pair(const std::pair<long, CCharString>&);

// std::__destroy_aux for CTCHeroOnlineScoreboard::CActivity -- STLport 4.6: run the destructor of every element of [first, last)
// Leaf: ??$__destroy_aux@PAVCActivity@CTCHeroOnlineScoreboard@@@std@@YIXPAVCActivity@CTCHeroOnlineScoreboard@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00567350, 51 bytes, `__fastcall` (first ecx, last edx, the tag by reference), `ret 4`.
// Identity (probable): 16-byte records with CCharStrings at +0/+4/+8 destroyed (reverse order) in CTCHeroOnlineScoreboard's code (callers: its destructor 0x00562FF0, the activity tree / vector helpers 0x00567BB0..0x00569D90); Ego_r.pdb CTCHeroOnlineScoreboard::CActivity {Name, Description, UnitOfMeasurement, NumDecPlacesToShow, LowerIsBetter} (16 bytes; Ego_r.pdb has vector<CActivity>::_Tidy and ~CActivity).
// Callees: the member destructors (CCharString::~CCharString 0x0099EAE0).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/CTCHeroOnlineScoreboard.h"
typedef CTCHeroOnlineScoreboard::CActivity TElement;
template void std::__destroy_aux<TElement*>(TElement*, TElement*, const std::__false_type&);

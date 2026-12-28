// std::_Construct(pair<const CCharString, pair<long, long> >*, const pair<const CCharString, pair<long, long> >&) -- STLport 4.6 _construct.h: null-tested placement copy
// Leaf: ??$_Construct@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00755C60, __fastcall; nothing in Fable.exe refers to it.
// Name: descriptive by its place, among the functions of map<CCharString, pair<long, long> >; two names in the bytes: a CCharString and two words.
// Callee: CCharString::CCharString(const CCharString&) 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "stlport/fable_containers.h"
#include "fable_string.h"
typedef std::pair<const CCharString, std::pair<long, long> > Value;
template void __fastcall std::_Construct(Value*, const Value&);

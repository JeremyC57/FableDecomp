// std::_Construct(std::pair<const CCharString, CCharString>*, const std::pair<const CCharString, CCharString>&) -- STLport 4.6 _construct.h
// Leaf: ??$_Construct@U?$pair@$$CBVCCharString@@V1@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@V1@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AA570; unreferenced in retail (no call, no data).
// Identity: the placement-new null test, then two CCharString copies (0x0099EC30); the pair of 0x009A9010 and 0x009AA470 (descriptive_names.tsv line).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
typedef std::pair<const CCharString, CCharString> Value;
template void __fastcall std::_Construct(Value*, const Value&);

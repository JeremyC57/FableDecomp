// Leaf: ?Insert@?$CVectorMap@VCCharString@@VCRegisteredTCInfo@CTCBase@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@@QAEXABVCCharString@@ABVCRegisteredTCInfo@CTCBase@@@Z
// CRegisteredTCTable_004e6d8a::Register(const CCharString& name, const CRegisteredTCInfo& info) -- push a (name, info) pair onto the table and mark it changed
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E6D8A, length 56 bytes.
// Callees: std::pair<CCharString, CTCBase::CRegisteredTCInfo>::pair(const CCharString&, const
// CRegisteredTCInfo&) @ 0x004D9D2F (out of line, builds the 16-byte temporary at [ebp-10h]),
// the retail vector push_back for 16-byte elements @ 0x004E40C3 (landed: PushBack_CElement16),
// CCharString::~CCharString @ 0x0099EAE0 (twice: the pair's inlined destructor destroys the info's
// string at +0x0c, then the name at +0).
// Shape: frame pointer, a 16-byte temporary, the arguments pushed straight from their slots
// (`push dword ptr [ebp+0Ch]`) but `this` kept in esi and the body ending in `leave`: the
// 0x004Exxxx def module with size optimisation and frame-pointer omission off
// (`#pragma optimize("y",off)` + `("s",on)`; the `gsy` form spills `this`, see GOTCHAS). The
// vector lives at +0 of `this` (push_back is called with ecx = this) and the "changed" flag is the
// byte at +0x0d. The manifest label (CBBBClientUser::OutputText) is a propagated name; the class
// is named by what the body does.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "fable_string.h"
#include "engine/CTCBase.h"
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> CEntry;
extern template std::pair<CCharString, CTCBase::CRegisteredTCInfo>::pair(const CCharString&, const CTCBase::CRegisteredTCInfo&);   // 0x004D9D2F
extern template void std::vector<CEntry>::push_back(const CEntry&);                                                         // 0x004E40C3
template void CVectorMap<CCharString, CTCBase::CRegisteredTCInfo>::Insert(const CCharString&, const CTCBase::CRegisteredTCInfo&);

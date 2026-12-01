// CVectorMap<CCharString, CTCBase::CRegisteredTCInfo>::Insert(const CCharString& key, const CTCBase::CRegisteredTCInfo& value) -- push a
//   (key, value) pair onto the map's vector and mark it dirty (the TC registry's insert, out of line in retail)
// Leaf: ?Insert@?$CVectorMap@VCCharString@@VCRegisteredTCInfo@CTCBase@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@@QAEXABVCCharString@@ABVCRegisteredTCInfo@CTCBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E6D8A, length 56 bytes.
// Callees: std::pair<CCharString, CTCBase::CRegisteredTCInfo>::pair(const CCharString&, const CRegisteredTCInfo&) @ 0x004D9D2F (out of
// line, builds the 16-byte temporary at [ebp-10h]), the vector push_back for 16-byte elements @ 0x004E40C3, CCharString::~CCharString
// @ 0x0099EAE0 (twice: the pair's inlined destructor destroys the info's string at +0x0c, then the name at +0).
// Shape: frame pointer, a 16-byte temporary, the arguments pushed straight from their slots, `this` kept in esi and the body ending in
// `leave`: size optimisation with frame-pointer omission off (`#pragma optimize("y",off)` + `("s",on)`).
// wfn1 WN1A (2026-12-01): ported onto engine/CTCBase.h (FABLE_RETAIL_CTCBASE_REGISTRY: CTCBase::CRegisteredTCInfo, the registry's
//   CVectorMap<CCharString, CRegisteredTCInfo>) and engine/CVectorMap.h's (key, value) Insert (FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE +
//   _VALUE_TYPE, the form the landed caller 0x004EE23F CTCBase::RegisterTCs uses). The row is FableWin.pdb 0x01BC2394
//   ?Insert@?$CVectorMap@VCCharString@@VCRegisteredTCInfo@CTCBase@@..@@QAEXABVCCharString@@ABVCRegisteredTCInfo@CTCBase@@@Z (was the made-up
//   CRegisteredTCTable_004e6d8a::Register over local SPair / CRetailVector_SPair models); the pair constructor 0x004D9D2F is Ego_r
//   ??0?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAE@ABVCCharString@@ABVCRegisteredTCInfo@CTCBase@@@Z (was ??0SPair@@).
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "engine/CTCBase.h"
// RHP23-2 form (declaration-only explicit specializations, ruling asked RN-W1A-1): the pair constructor 0x004D9D2F and push_back 0x004E40C3
// are out of line in retail and landed elsewhere; declared here so this object emits no same-TU copy of their (NEQ-reaching) bodies.
template<> std::pair<CCharString, CTCBase::CRegisteredTCInfo>::pair(const CCharString& a, const CTCBase::CRegisteredTCInfo& b);
template<> void std::vector<std::pair<CCharString, CTCBase::CRegisteredTCInfo> >::push_back(const std::pair<CCharString, CTCBase::CRegisteredTCInfo>& x);

template void CVectorMap<CCharString, CTCBase::CRegisteredTCInfo>::Insert(const CCharString& key, const CTCBase::CRegisteredTCInfo& value);

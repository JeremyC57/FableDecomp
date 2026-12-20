// CMediaType::Set(const CMediaType&) -- DirectShow mtype.cpp: the CMediaType overload forwards to the AM_MEDIA_TYPE overload
//   (VC7.1 tail-calls it, `jmp 0x00CB1E50`)
// Vendor: strmbase mtype.cpp `HRESULT CMediaType::Set(const CMediaType& rt) { return Set((AM_MEDIA_TYPE &) rt); }`
// Leaf: ?Set@CMediaType@@QAEJABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB2020, 5 bytes (`jmp 0x00CB1E50`, CMediaType::Set(const AM_MEDIA_TYPE&)).
//   CBasePin::SetMediaType 0x00CA80A0 already binds this spelling (its vendor-proof relocation +9 names it).
// Names (CX1 CX1_MTYPE_1, link-first group 1): strmbase amfilter.cpp's call relocation in 0x00CA80A0 (vendor_signatures.tsv) and
//   the mtype.cpp body; the class key is `class` (mtype.h), which the V1 back-reference carries. Was the free forwarder
//   stand-in `_Forward` (extern "C", the 56-home spelling).
// Model: the shared engine/CMediaType.h (FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23) with the opt-in FABLE_RETAIL_CMEDIATYPE_SET (mtype.h's two
//   Set overloads).
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CMEDIATYPE_SET
#include "rebuild_abi.h"
#include "engine/CMediaType.h"

long CMediaType::Set(const CMediaType& rt)
{
    return Set((const _AMMediaType&)rt);
}

// CSalBaseVoice::EAXGet(const _GUID* guid, int property, void* pValue, int size) -- slot 16 of the GameCODA voice vtables: read an EAX
//   source property of this voice through the EAX object (0x0143BB70) when the voice is a software voice (slot 4); else -9
// Leaf: ?EAXGet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C59820, 55 bytes, thiscall `ret 10h`.
// Name: slot position (R-NFB18-1 / R-NFB22-1 form). GameCODA SDK 2.10 declares ?EAXGet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z (CODAApi.lib
//   Release SalBaseVoice.obj defines it) in the slot after EAXSet, and retail has this body at slot 16 of all five voice vtables, after the
//   landed ?EAXSet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z 0x00C597E0 at slot 15. The body differs: the SDK COMDAT is the 8-byte stub
//   `mov eax,-9 ; ret 10h`, the native fork forwards to the EAX object as its EAXSet does (NFB23 evidence/SDKCMP.txt). So
//   descriptive_names basis `slot-position (SDK 2.10 fork; body differs)`. Was the stand-in ?GetEAXProperty@CCodaVoice@@UAEJPBXKPAXK@Z
//   (NFB23 run bvleaf, SalSw wave step 05).
// Identity: slot 16 (+0x40) of the voice base vtable 0x012B5C10 and of the derived voice vtables (data references only); no code
//   reference, no binding as a target.
// Model: `this` is engine/CSalBaseVoice.h; m_pEAXSource +0x50; slot 4 is IsSoftware (base 0x00C3F430 false, software 0x00C3F500 true).
// Callee: 0x00C4E380 on the object at 0x0143BB70, still on the landed stand-in spelling this row binds today
//   (?GetVoiceProperty@CEAXManager@@QAEJKPAXKPAUCEAXVoice@@@Z, its landed self), through a row-local
//   view on CODA.m_EAX (0x0143BB58 + 0x18): its respell (the SDK's CCodaEAX, as the landed EAXSet spells its own callee) is that row's cut, not this one's.
// Shape: `ret 10h` (four stack arguments, the first unused); the EAX source is loaded first, then (property, value, size) pushed.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalBaseVoice.h"

struct CEAXVoice;
class CEAXManager {                                 // landed stand-in spelling of the EAX object for the 0x00C4E380 call
public:
    long GetVoiceProperty(unsigned long id, void* data, unsigned long size, CEAXVoice* voice);   // 0x00C4E380
};
#include "engine/CCodaContext.h"   // CODA 0x0143BB58

int CSalBaseVoice::EAXGet(const _GUID* guid, int property, void* pValue, int size)
{
    if (IsSoftware())
        return ((CEAXManager*)CODA.GetEAX())->GetVoiceProperty(property, pValue, size, reinterpret_cast<CEAXVoice*>(m_pEAXSource));
    return -9;
}

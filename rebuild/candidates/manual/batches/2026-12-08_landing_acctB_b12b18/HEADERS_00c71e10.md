# Header overlays for rows 0x00C71E10 / 0x00C71E90 (b1208 run 18, B12B) -- touches A-area headers (CSalOpenAL.h, CSalOpenALVoice.h)

Copies of the current `rebuild/include/engine/<file>`; the two edited files take add-only `#ifdef` sections (diff: 0 lines removed;
with the macros undefined each compiles token-identical to the repo copy). `pin_asserts.py` pinned 0 (no asserts in either).
CodaEnvironment.h, EAX40.h and CCodaObjectBase.h are UNCHANGED copies: CSalOpenAL.h includes them by bare name, and MSVC only finds
them next to the includer, so once CSalOpenAL.h and CSalOpenALVoice.h both sit in the overlay the includees must too (without them cl
hangs under Wine instead of reporting C1083). They are not hand-back headers.

| Header | Opt-in macro | What it adds | Evidence |
|---|---|---|---|
| engine/CSalOpenALVoice.h | `FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES` | public `virtual int EAXSet(const _GUID *,int ,void * ,int );` and `EAXGet` (same signature) at the top of the class. Declarations only (no ctor, dtor or vftable). | Slots 15 / 16 of vtable 0x012BEE40 (CSalOpenALVoice, as 0x00C724F0) hold 0x00C71E10 / 0x00C71E90; base CSalBaseVoice::EAXSet 0x00C597E0 (GameCODA SDK SalBaseVoice.obj). |
| engine/CSalOpenAL.h | `FABLE_RETAIL_CSALOPENAL_EAX_ERRORS` (needs `_CODA_OPENAL_BUFFER_PASS26`) | `enum { AL_INVALID_NAME=0xA001, AL_INVALID_VALUE=0xA003, AL_INVALID_OPERATION=0xA004 };` and `enum { C_ERR_INVALIDPARAM=-3 };` after the PASS26 includes. | AL/al.h values; retail compares 0xA001 / 0xA003 / 0xA004 in both rows; retail CodaGetErrorString 0x00C3CBD0 maps -3 to "C_ERR_INVALIDPARAM". |
| engine/CSalOpenAL.h | `FABLE_RETAIL_CSALOPENAL_EAXGET` | inline `int EAXGet(const GUID*,unsigned int,unsigned int,void*,unsigned int)` (twin of the SDK inline EAXSet, resolves "EAXGet") and the member `m_pEAXGet` at +0xF4, split out of the opaque bytes in all three layout branches (DIMENSION_PARAMS: Opaque0f4[4]; PASS26 default: Opaque0f4[0x0c] -> m_pEAXGet + Opaque0f8[8]; non-PASS26: Opaque0f4[0xbc] -> m_pEAXGet + Opaque0f8[0xb8]). | 0x00C71E90 reads / writes 0x0143BEA4 = g_OpenAL (0x0143BDB0) + 0xF4 and pushes "EAXGet" 0x012B8B88 to ALGetProcAddress 0x00C4D740. |

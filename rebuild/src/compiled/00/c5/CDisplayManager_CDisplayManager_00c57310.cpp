// CSalOutputDs::~CSalOutputDs() -- EH-framed destructor: own vftable (0x012B8DF8), Release() expanded in line (ReleaseBuffer through the constant vftable slot
// +0x14, the IDirectSound at m_pDs released, CoUninitialize, the pointer cleared), then the inline base destructors restore ??_7CCodaObjectBase (0x012B5868).
// Leaf: ??1CSalOutputDs@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57310, 97 bytes, built under /EHsc (EH state 0 covers the body; unwind funclet row 0x012162B0).
// Name: the destructor of the class whose vftable it stores (0x012B8DF8 = ??_7CSalOutputDs@@6B@, the table ??0CSalOutputDs 0x00C572F0 stores). GameCODA SDK
//   2.10 SalOutputDs.obj defines ??1CSalOutputDs@@UAE@XZ as 49 bytes without an EH frame (11 structural differences): slot-position / stored-vftable basis.
//   Was ??1CDisplayManager@@QAE@XZ (a stand-in: the real ??1CDisplayManager@@UAE@XZ is 0x009C01C0).
// Model (NFB35 run ds3): engine/CSalOutputDs.h; the source is `Release();`, as the SDK's 49-byte body is. Retail expands Release in line, so its definition
//   must be in this translation unit: the Release row 0x00C57010 is included below (the SDK's SalOutputDs.cpp holds both). The base destructors are the
//   inline bodies of engine/CSalOutputKS.h (FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS) and engine/CCodaObjectBase.h (FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR).
//   The HEAD row needed a force-inline helper to keep the virtual call; the natural form does not.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "../src/compiled/00/c5/CSoundDevice00c57010_ReleaseVolume_00c57010.cpp"

CSalOutputDs::~CSalOutputDs()
{
    Release();
}

// CCodaSource::IsCreated() const -- slot 2 of the GameCODA source vftables 0x012B5A88 / 0x012B5AB0 / 0x012B7B88: created while the caps word
//   is not -1 (CCodaSource::Release stores -1)
// Leaf: ?IsCreated@CCodaSource@@UBE_NXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3CFB0, 8 bytes (`cmp dword ptr [ecx+0Ch],-1 ; setne al ; ret`).
// Names (CX1 CX1_CODASRC_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib defines ?IsCreated@CCodaSource@@UBE_NXZ only
//   as pick-any COMDATs (selection 2) in CodaSource.obj / CodaContext.obj / Coda2DSource.obj, byte-identical (8 bytes). Was
//   ?HasIndex_00c3cfb0@CClass_00c3cfb0@@QAEEXZ (a tiny-body placeholder).
// Option S include row (the 0x008D4720 form): the SDK body is in-class (engine/CCodaSource.h, FABLE_RETAIL_CCODASOURCE_INLINE_QUERIES: the
//   explicit bool conversion is the SDK's text, as its debug build CODAApiDbg.lib shows), so CCodaSource's destructor unit 0x00C3CF40, which
//   emits the vftable, emits it as a pick-any COMDAT whose bytes equal retail's here; it is included below with no code of its own.
#include "../src/compiled/00/c3/CAIStateGroupCreatureUseCoverBase_CAIStateGroupCreatureUseCoverBase_00c3cf40.cpp"

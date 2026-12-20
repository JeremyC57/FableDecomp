// CCodaSource::Is3D() const -- slot 1 of the GameCODA source vftable 0x012B5A88 (and of the 2D source vftable 0x012B7B88): a plain source is not 3D
// Leaf: ?Is3D@CCodaSource@@UBE_NXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3CFA0, 3 bytes (`xor al,al ; ret`) + int3 padding.
// Names (CX1 CX1_CODASRC_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib defines ?Is3D@CCodaSource@@UBE_NXZ only as
//   pick-any COMDATs (selection 2) in CodaSource.obj / CodaContext.obj / Coda2DSource.obj, byte-identical (3 bytes); the 3D source vftable
//   0x012B5AB0 overrides the slot with 0x00C3D990. Was ?Get@T@@QAE_NXZ, a strong stand-in some forty rows define.
// Option S include row (the 0x008D4720 form): the SDK body is in-class (engine/CCodaSource.h, FABLE_RETAIL_CCODASOURCE_INLINE_QUERIES), so the
//   unit that emits the vftable, CCodaSource's destructor 0x00C3CF40, emits it as a pick-any COMDAT whose bytes equal retail's here; it is
//   included below with no code of its own.
#include "../src/compiled/00/c3/CAIStateGroupCreatureUseCoverBase_CAIStateGroupCreatureUseCoverBase_00c3cf40.cpp"

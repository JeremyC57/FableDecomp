# CX1_CODASRCHDR_1: three guarded, default-off GameCODA SDK opt-ins on the shared CCodaSource and CCodaBufferQueue headers (the source's inline destructor, its inline Is3D / IsCreated bodies, and the queue's out-of-line constructor)

CX1 link-first hand kit (header-only kit (no rows), prerequisite of CX1_CODASRC_1, as CX1_CODAQHDR_1 was of CX1_CODAQ_1 (coordinator rulings 2026-12-20): CODASRC_1's funclet rows 0x01214F80 / 0x01214F88 / 0x012152F0 include their parents' sources (0x00C3CF40 / 0x00C42D60), which the header step cannot compile against HEAD headers). Hand-assembled; the patch is `logs/edits.patch`. Built at 42010bb3b1. Gated at 42010bb3b1: `KIT_CX1_CODASRCHDR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (0).** .

**Headers.** Two headers, three add-only opt-ins; each default branch is unchanged, and no includer defines the new macros, so no includer's preprocessed text changes.
- (1) engine/CCodaSource.h, FABLE_RETAIL_CCODASOURCE_INLINE_DTOR (default off): the GameCODA SDK 2.10 inline destructor `virtual ~CCodaSource() { Release(); }` in place of the out-of-line declaration. Evidence: CODAApi.lib emits ??1CCodaSource@@UAE@XZ only as pick-any COMDATs (selection 2) in CodaContext.obj and Coda2DSource.obj (vptr store, the direct Release call, the queue's inline destructor, ~CCodaObject) and inlines it into ??_GCCodaSource@@UAEPAXI@Z in CodaSource.obj; retail 0x00C3CF40 is the out-of-line copy that the deleting destructor 0x00C3CFC0 and the 2D / 3D source destructors 0x00C3D0D0 / 0x00C3D0E0 call. It needs FABLE_RETAIL_PASS22_CCODA3D_CREATE (Release) and FABLE_RETAIL_CCODABUFFERQUEUE_SDK (the queue's inline destructor).
- (2) engine/CCodaSource.h, FABLE_RETAIL_CCODASOURCE_INLINE_QUERIES (default off): the SDK's in-class bodies `virtual bool Is3D()const{return false;}` and `virtual bool IsCreated()const{return (bool)(m_ffCaps!=(unsigned int)-1);}`. Evidence: CODAApi.lib emits ?Is3D@CCodaSource@@UBE_NXZ (3 bytes) and ?IsCreated@CCodaSource@@UBE_NXZ (8 bytes) only as pick-any COMDATs (selection 2) in CodaSource.obj, CodaContext.obj and Coda2DSource.obj, byte-identical to retail 0x00C3CFA0 / 0x00C3CFB0 (slots 1 and 2 of the native source vftable 0x012B5A88; 0x00C3CFB0 also slot 2 of the 3D and 2D vftables 0x012B5AB0 / 0x012B7B88, 0x00C3CFA0 slot 1 of the 2D vftable; no other vftable holds either). The explicit bool conversion is the spelling VC7.1 compiles to the SDK's `cmp dword ptr [ecx+0Ch],-1 ; setne al` (the plain comparison adds a zero-extend: 12 bytes against 8).
- (3) engine/CCodaBufferQueue.h, FABLE_RETAIL_CCODABUFFERQUEUE_CTOR (default off, separate from FABLE_RETAIL_CCODABUFFERQUEUE_SDK so the CX1_CODAQ_1 objects do not change): the declaration of the SDK's out-of-line constructor ??0CCodaBufferQueue@@QAE@XZ (CODAApi.lib CodaBufferQueue.obj, strong, 31 bytes, byte-identical to retail 0x00C44250, called by CCodaSource's constructor 0x00C42D60).
- Neither header has a FABLE_STATIC_ASSERT, so no __LINE__-named typedef moves.

**No rows.** The proof is step 4b: every includer of either header is equivalent (0 differ). CX1_CODASRC_1 then puts 0x00C3CF40, 0x00C42D60, 0x00C44250 and the include rows 0x00C3CFA0 / 0x00C3CFB0 / 0x00C3CFC0 on these opt-ins with no header change of its own.

**Link items cleared (0).** none (prerequisite of CX1_CODASRC_1).

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: three guarded, default-off GameCODA SDK opt-ins on the shared CCodaSource and CCodaBufferQueue headers (the inline source destructor, the inline Is3D / IsCreated bodies, the queue constructor), 0 rows, 0 tracker moves (CX1 kit CX1_CODASRCHDR_1)`
- Body: `Three guarded, default-off opt-ins: engine/CCodaSource.h gains the GameCODA SDK 2.10 inline destructor (Release, then the queue's inline destructor) and the SDK's in-class Is3D / IsCreated bodies, and engine/CCodaBufferQueue.h declares the SDK's out-of-line constructor; the SDK emits the first three only as pick-any COMDATs and the constructor strong, all byte-identical to retail. No includer defines the new macros, so no includer's object changes. Built at 42010bb3b1: 0 moves expected (none).`

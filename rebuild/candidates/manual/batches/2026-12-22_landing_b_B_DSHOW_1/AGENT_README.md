# B_DSHOW_1: DirectShow base-class slot functions and destructors, and the libvorbis ilog2 statics, get their own names

Account B link-first kit (B4; sheets DSHOW_SLOTS and VORBIS_ILOG2). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_DSHOW_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 005da98596. Gated at c23ea59218.

**DirectShow (8 homes).** The functions are landed under made-up names, so the vftables and the callers that use the library's names find no definition.
Each name comes from the vendor object (BaseClasses of the DirectX SDK Summer 2004) that holds the function with equal bytes, and from its place in retail.

| Home | Name | Place in retail |
|---|---|---|
| 0x00CA8880 0x00CA8890 0x00CA88A0 | CBaseOutputPin::EndOfStream, BeginFlush, EndFlush | slots 14 to 16 of the IPin table 0x012BF760; the IPin order separates the three equal bodies |
| 0x00CAA3B0 | CMemAllocator::Free | slot 4 of 0x012BF83C, before the landed Alloc |
| 0x00CAA6E0 | QzCComPtr<IPinConnection>::~QzCComPtr | called by the funclet 0x01216FE0 only |
| 0x00CACD60 | CBaseDispatch::~CBaseDispatch | called by the funclet 0x012171F3 only |
| 0x00CAEFB0 | CMediaPosition::~CMediaPosition | called by the vendor destructors 0x00CAF070 (~CPosPassThru) and 0x00CAFD90 (~CRendererPosPassThru) |
| 0x00CAEEA0 | CGenericList<CDeferredCommand>::~CGenericList | called by four funclets of CCmdQueue |

**Form.** The funclet row 0x012171A0 includes 0x00CAEFB0; no edit. The three CBaseOutputPin functions are member definitions on engine/CBaseOutputPin.h. No shared header is edited.

**Compiler flag** (one change in CATALOG_EDITS.tsv). 0x00CA17A0 gets /Gr. No byte of this row asks for it: it is the landed flag of the included unit 0x00CA17C0, so that both rows compile the unit in the same way.

**libvorbis ilog2 (8 rows).** The library has one `static int ilog2` in each file, and so has retail: 0x00C8DB60 (info.c), 0x00C8F060 (block.c), 0x00CA17A0 (floor1.c). At HEAD every one is an external @ilog2@4, and a link binds all callers to one of them.
In 0x00C8F200, 0x00C8F5F0, 0x00C8FF00 and 0x00C8E6E0 the declaration becomes the static with the library's body; in 0x00CA17C0 the existing definition becomes static. The three homes are include rows of a caller in their own file.
0x00C9EC20 (mapping0.c) keeps the external name; nobody binds it.

**Row-local models** (`logs/local_models.log`, REVIEW lines). Each is needed by one row only, so none goes into a shared header.
- 0x00CAA6E0: QzCComPtr<T> (wxutil.h) and IPinConnection. 0x00CACD60: CBaseDispatch (ctlutil.h) and ITypeInfo. 0x00CAA3B0: CMemAllocator with the one member that is defined here. No shared header has them.
- 0x00CAEFB0: the row's own class takes the real name CMediaPosition; the model is unchanged and is `__declspec(novtable)`, as landed, so the object emits no vftable.

**Copies.** `logs/copies.txt` (kit rows) and `logs/definers.txt` (landed rows that emit one of the new names). The copy of ~CGenericList is identical to its home.

**Left out, for B_DSHOW_2.** The five deleting destructors 0x00CA7340, 0x00CA73D0, 0x00CAAF90, 0x00CAB750 and 0x00CABC60, the destructor 0x00CA7A20, and with them 0x00CA7310 and 0x00CAA410, which are only needed for the first five. They match, but their row-local class models are incomplete: the vftables in their objects hold pure functions, or fewer slots, where retail has functions of CBaseFilter, CBaseRenderer, CBasePin and CBaseAllocator, so the class-table check stops.
0x00CAAAC0 CBaseFilter::~CBaseFilter and 0x00A3BD00 are left for the same reason. No row of this kit binds a new name of one of them.

**Link order.** Five DirectShow homes (not 0x00CAA6E0, 0x00CACD60, 0x00CAEFB0) and the three ilog2 homes are in LINK_BREAKING_OPEN. 0x00CAA6E0 and 0x00CACD60 are here because both are landed as CTexture::Uninitialise, the name of 0x009F9F70, while their funclets bind the names above. 0x00CAEFB0 is here because the vendor units call it by its real name (added by account A).
The callers 0x00C8F200, 0x00C8F5F0, 0x00C8FF00, 0x00C8E6E0 and 0x00CA17C0 hold the statics of the ilog2 homes.

**Homes that change from strong to pick-any.** Members of class templates are pick-any COMDATs.
Homes: 0x00CAA6E0, 0x00CAEEA0. The three ilog2 homes change from external to file static.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object.

**Tests.** `logs/kit_tests.log`. The landed tests are unchanged. **Moves.** EXPECTED_MOVES.tsv (8). 0x00CAA6E0 and 0x00CACD60 leave agree_pdb: CTexture::Uninitialise is a PDB name, but the name of the byte twin 0x009F9F70. No SDK name is in a PDB name set, so the DirectShow rows with a vendor proof line are agree_std or agree_unverified and the others agree_descriptive (DESCRIPTIVE.tsv).

## Landing

- Queue subject: land: B_DSHOW_1, eight DirectShow base-class functions get their SDK names and libvorbis ilog2 becomes a file static
- Body: 16 rows. Four slot functions and four destructors of the DirectShow base classes close the names that callers and unwind funclets use; ilog2 is one static per libvorbis file, as in retail.

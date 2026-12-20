# CX1_CODASNPHDR_1: guarded, default-off GameCODA opt-ins on the shared CCodaSource / CSalBuffer / CSalOpenALBuffer / CCodaEAX headers for the CCodaSource slice (SetNotPlaying, SetBuffer, CanPlayRemote, CanPlayBuffer, CSalBuffer::Use, CCodaSource::Release)

CX1 link-first hand kit. This is a header-only kit (no rows) and a prerequisite of CX1_CODASNP_1 (and of the next two kits of the slice, CX1_CODAUSE_1 and CX1_CODAREL_1, so they need no second header-only kit), as CX1_CODASALVTHDR_1 was of CX1_CODASALVT_1. In CODASNP_1, 0x00C43530 (CanPlayRemote) is an Option S include row of 0x00C43D30's unit (main's ruling (a)), so it reaches the CCodaSource.h opt-in through its parent's text. EXTRA_RULES "CODASNP_1 scope" puts such an opt-in in a header-only precursor. The same applies to CX1_CODAREL_1: its row 0x00C44170 is staged by hand (a DATA_ADDEND row that respell_batch reverts), and a header edit carried in a kit stops `--headers` when it reaches a row respell_batch does not prove. The kit was assembled by hand from the three kits' header edits.

**Rows (0).** .

**Headers.** Four guarded, add-only opt-ins. All four are default off, and no landed includer defines any of the macros.
- engine/CCodaSource.h FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING (for CX1_CODASNP_1). It declares the CCodaSource members CODASNP_1's rows define and call, with names and access letters copied from GameCODA SDK 2.10 CODAApi.lib CodaSource.obj (no PDB set names GameCODA). The members, with the SDK COMDAT selection and size:
  - public SetBuffer: nodup, 170 bytes; retail 0x00C43E20.
  - private SetNotPlaying: nodup, 160 bytes; retail 0x00C436C0.
  - private CanPlayRemote: nodup, 61 bytes; retail 0x00C43530, also inlined by CanPlayBuffer.
  - private CanPlayBuffer: nodup, 176 bytes; retail 0x00C43D30.
  - the SDK inline accessors IsMixing / IsVoiceOwned: CODAApiDbg.lib COMDAT form `(bool)(m_ffStatus & mask)`.
  - IsStereoFilter, under `#ifndef FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29`. Its text is the landed PASS29 text, which emits exactly the SDK's 9-byte pick-any COMDAT, so every copy is identical.
  - IsFilter: emits exactly the SDK's 29-byte pick-any COMDAT (the stereo bit, then m_Params.pLPFilter / pEQFilter).
- engine/CSalBuffer.h FABLE_RETAIL_CSALBUFFERBASE_ISREMOTE. It adds the SDK inline ?IsRemote@CSalBufferBase@@QBE_NXZ (CODAApiDbg.lib SalBufferBase.obj COMDAT: `(bool)(m_ffStatus & 4)`), which CanPlayBuffer inlines.
- engine/CSalOpenALBuffer.h FABLE_RETAIL_CSALOPENALBUFFER_ISCREATED_INLINE (for CX1_CODAUSE_1). In place of the out-of-line declaration it puts the SDK inline ?IsCreated@CSalOpenALBuffer@@QBE_NXZ (CODAApi.lib SalBuffer.obj pick-any COMDAT, 7 bytes: the status word's bit 0); CSalBuffer::Use 0x00C3C750 inlines it (`test byte ptr [esi+38h],1`). No landed row defines or calls the out-of-line form.
- engine/CCodaEAX.h FABLE_RETAIL_CCODAEAX_SOURCE_FRIEND (for CX1_CODAREL_1): `friend class CCodaSource;`. Inferred: CCodaSource::Release 0x00C44170 reads the private m_pEAXListener (+0xe4) of CODA's EAX context directly; the SDK body reads it at its own offset with no accessor call. Friendship keeps the member access without an invented accessor name, following the landed CSalBaseVoice friend in the same header.

**Probe.** The rows of the three kits were compiled on these headers with VC7.1 RTM (worktree at 963fea16ee). Every leaf differs from retail in relocation fields only: CODASNP_1's 0x00C436C0, 0x00C437C0, 0x00C43810, 0x00C43E20, 0x00C43F80, 0x00C43EC0, and 0x00C43D30 / 0x00C43530 compiled from one unit; CODAUSE_1's 0x00C3C750; CODAREL_1's 0x00C44170.

**Gated at b8e6951634: `KIT_CX1_CODASNPHDR_1_GATES_PASS` (`logs/land_check.log`).**

**No rows.** The proof is step 4b: every landed includer of the four headers compiles to the same object.

**Link items cleared (0).** None; this kit is a prerequisite of CX1_CODASNP_1.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: guarded, default-off GameCODA opt-ins on the shared CCodaSource / CSalBuffer / CSalOpenALBuffer / CCodaEAX headers for the CCodaSource slice, 0 rows, 0 tracker moves (CX1 kit CX1_CODASNPHDR_1)`
- Body: `Four guarded, default-off opt-ins declare what the next three CCodaSource-slice kits define and call: the SDK 2.10 CCodaSource members SetBuffer, SetNotPlaying, CanPlayRemote and CanPlayBuffer with their inline accessors on engine/CCodaSource.h, CSalBufferBase::IsRemote on engine/CSalBuffer.h, the inline CSalOpenALBuffer::IsCreated on engine/CSalOpenALBuffer.h, and CCodaSource's friendship of CCodaEAX on engine/CCodaEAX.h; no includer's object changes.`

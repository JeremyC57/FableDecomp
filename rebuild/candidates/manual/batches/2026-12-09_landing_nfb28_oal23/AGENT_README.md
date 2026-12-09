# run oal23 (agent NFB28, 2026-12-09): the OpenAL 2D / 3D voice class cut (11 rows)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h, CSalOpenAL2DVoice.h, CSalOpenAL3DVoice.h (add-only: 10 + 7 + 6 lines added, 0 removed or
changed; CSalOpenAL.h and the voice headers carry account B's opt-ins); CATALOG_CHANGES 7 lines (/EHsc on the thin rows); T3_PULL 2 lines
(rename2 0x00C56860 / 0x00C56CD0; gates run with REL=rename2); TABLE_CHANGES 4 delete + 4 add; relabel 9; DESCRIPTIVE_NAMES 11.
HAND_TABLE_CHANGES is empty. Base: wt_BEH69 = main at e7eb469b38. Stacks on nothing unlanded.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C56860 | `?Create_00c56860@@YAPAUCDerived_00c56860@@XZ` -> `?Create3DVoice@CSalOpenAL@@UAEPAVCSalVoice@@XZ` | natural /EHsc TU: `return new CSalOpenAL3DVoice;` on the shared headers |
| 0x01216270 | funclet of 0x00C56860 (follows the parent) | source unchanged |
| 0x00C564C0 | `??0C3DAnimationUtil_Derived_012b8cc8@@QAE@XZ` -> `??0CSalOpenAL3DVoice@@QAE@XZ` | thin row of 0x00C56860 (implicit ctor) |
| 0x00C564E0 | `?Get@T@@QAE_NXZ` -> `?Is3D@CSalOpenAL3DVoice@@UBE_NXZ` | thin row of 0x00C56860 (inline virtual) |
| 0x00C568C0 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` -> `??_GCSalOpenAL3DVoice@@UAEPAXI@Z` | thin row of 0x00C56860 |
| 0x00C568E0 | `_Forward` -> `??1CSalOpenAL3DVoice@@UAE@XZ` | thin row of 0x00C56860 (implicit dtor) |
| 0x00C56CD0 | `?Create_00c56cd0@@YAPAUCDerived_00c56cd0@@XZ` -> `?Create2DVoice@CSalOpenAL@@UAEPAVCSalVoice@@XZ` | natural /EHsc TU |
| 0x01216290 | funclet of 0x00C56CD0 (follows the parent) | source unchanged |
| 0x00C56810 | `??0C3DAnimationUtil_Derived_012b8d48@@QAE@XZ` -> `??0CSalOpenAL2DVoice@@QAE@XZ` | thin row of 0x00C56CD0 |
| 0x00C56830 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@...` -> `??_GCSalOpenAL2DVoice@@UAEPAXI@Z` | thin row of 0x00C56CD0 |
| 0x00C56850 | `_Forward` -> `??1CSalOpenAL2DVoice@@UAE@XZ` | thin row of 0x00C56CD0 |

## The class cut: closing proof (verified)
Two independent lines agree.
1. **Factory slot.** Retail vftable 0x012B8C18 (12 slots, the OpenAL platform; SDK `??_7CSalOpenAL@@6B@` has 12) holds 0x00C56CD0 in slot 4
   and 0x00C56860 in slot 5 (their only retail references, 0x012B8C28 / 0x012B8C2C). SDK 2.10 CODAApi.lib Release SalOpenAL.obj:
   slot 4 `?Create2DVoice@CSalOpenAL@@UAEPAVCSalVoice@@XZ`, slot 5 `?Create3DVoice@...`. 0x00C56CD0 stores vftable 0x012B8D48, 0x00C56860
   stores 0x012B8CC8.
2. **Override set.** Against `??_7CSalOpenALVoice@@6B@` 0x012BEE40 (20 slots): 0x012B8CC8 differs in slot 0 and slot 5 only
   (0x00C564E0 `mov al,1 ; ret`, byte-identical to SDK `?Is3D@CSalOpenAL3DVoice@@UBE_NXZ`; base slot 5 is `?Is3D@CSalVoice` 0x00C3F440);
   0x012B8D48 differs in slot 0 and slot 19 only (0x00C73340: SDK `?GetBufferID@CSalOpenAL2DVoice@@MAEHAAVCSalBuffer@@AAI@Z`, 62 bytes,
   23 of 23 instructions, 0 structural and 0 layout differences). The SDK tables override exactly Is3D (3D) and GetBufferID (2D).
- sdkcmp2 (evidence/SDKCMP.txt): both `??0` 18 bytes 7 / 7 instructions equal; both `??_G` 30 bytes 11 / 11 equal (relocations masked);
  factories 41 v 83 bytes (the EH frame), 16 structural differences.
- One VC7.1 /EHsc TU per class with **no declared constructor or destructor** (`CSalVoice* CSalOpenAL::CreateNDVoice() { return new
  CSalOpenALNDVoice; }`) emits the factory, its funclet, the out-of-line implicit `??0`, `??_G`, the implicit `??1` and (3D) the inline
  Is3D, all byte-equal to retail; the `??_G` call relocation names `??1CSalOpenALNDVoice` (checked with llvm-objdump -r), not `??1CSalOpenALVoice`.

## Corrections to inherited flags (F-NFB27-1 / 1b)
- The destructor pairing was crossed. By slot 0: 0x012B8CC8 (3D) -> `??_G` 0x00C568C0 -> `??1` 0x00C568E0; 0x012B8D48 (2D) -> `??_G`
  0x00C56830 -> `??1` 0x00C56850.
- 0x012B8D48 has 20 slots, not 21: 0x012B8D98 is another class's vftable (stored by code at 0x00C56D3A / 0x00C56D62) and 0x00C56E40 is
  its slot 0 (calls 0x00C56D60). The 2D class adds no virtual. 0x00C56E40 is not in this run (flag F-NFB28-2).

## Headers (all add-only; default off; name them to account B)
- engine/CSalOpenAL.h: `FABLE_RETAIL_CSALOPENAL_CREATE_VOICE` (5 virtual declarations after the destructor, SDK slots 1..5: Create,
  Release, SetCaps, Create2DVoice, Create3DVoice).
- engine/CSalOpenAL3DVoice.h: `FABLE_RETAIL_CSALOPENAL3DVOICE_IS3D` (inline `virtual bool Is3D() const { return true; }`).
- engine/CSalOpenAL2DVoice.h: `FABLE_RETAIL_CSALOPENAL2DVOICE_GETBUFFERID` (declaration of the GetBufferID override).
- The two voice headers sit behind B's `FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31`; the two parent rows define it (with
  CODA_OPENAL_BUFFER_PASS26 and CCODACONTEXT_PROCESS, as B's 0x00C71E10 does). No macro is retired.
- logs/ppid.txt: 13 landed includers, all `same`; no landed file defines a new macro. evidence/B_ROWS_REGRADE.txt: B's three rows and the
  three other CSalOpenAL.h includers regraded read-only with the headers overlaid.

## Tables
- Census before the 4 deletes (rule a): the spellings `C3DAnimationUtil_Derived_012b8cc8`, `C3DAnimationUtil_Derived_012b8d48`,
  `CDerived_00c56860`, `CDerived_00c56cd0` occur in no landed source or test outside the four run rows that are rewritten (grep over
  rebuild/src and rebuild/tests). No witness to move.
- The existing line `??0CSalOpenALVoice@@QAE@XZ 00c72600 00c564c0` keeps a valid witness: the 0x00C564C0 leaf still calls it.
- The stand-in callee spellings of the old `??_G` / `_Forward` rows (`CLandscapeBackgroundPatch_dtor_*`, `free_engine`,
  `ForwardTarget_00c3f3d0`) have no table line of these rows (`?free_engine@@YAXPAX@Z` is witnessed by 0x00C6AC30, outside the run): nothing to delete.

## Not clean / inferred
- **Basis of the two `??_G`** (RULINGS_NEEDED RN-NFB28-1): filed as slot-position (compiler-generated, standing ruling); the SDK bodies have
  the same 11 instructions (different call target), so one-source would also be defensible.
- **Return type and constness** of the factories and Is3D come from the SDK symbols only (one source).
- 0x00C73340 (slot 19 of the 2D table) keeps its stand-in self `?GetSampleData@CAudioDeviceOpenAL@@...`; the vftable this run's 2D TU
  emits names `?GetBufferID@CSalOpenAL2DVoice` there (COMDAT data, not graded). Debt D-NFB28-1; its respell is the next run (oal2d_gb).
- The platform vftable 0x012B8C18 keeps two stand-in bindings (`??_7CParticleTypePair_00c55cd0@@6B@`, `??_7CAudioContext@@6B@`); it is
  `??_7CSalOpenAL@@6B@` by the SDK slot count and slots 4 / 5 (flag F-NFB28-1). Not touched.
- pk: `??3CCodaObjectBase` NOREAD / ADDR_CONFLICT(EQ) at 0x00C33100 on the two funclet rows, as at HEAD (the waived kind of nfb27_oal).
- The thin rows include the parents by their landed file names `global_Create00c56860_00c56860.cpp` / `global_Create00c56cd0_00c56cd0.cpp`:
  if those files are renamed at landing, change the 7 #include lines (and the 2 funclet rows').

## Gates
See evidence/GATES.txt (all pass; land_check pre stops only at the open claim).

## Landing caution: do not grade CSalOpenAL.h through FABLE_HDR_OVERLAY
engine/CSalOpenAL.h includes `"CodaEnvironment.h"` by same-directory lookup. An overlay copy outside rebuild/include/engine breaks that for
any TU that includes `engine/CSalOpenAL.h` directly (0x00C4DE00, 0x00C71870, 0x00C4D9B0): clang reports the missing file and cl under Wine
spins instead of failing (seen on 0x00C4DE00). The run's own rows reach it through CSalOpenALVoice.h and grade under an overlay. Install the
three headers at their paths (as the after sandbox and evidence/B_ROWS_REGRADE.txt do) before regrading includers.

# B_GIFRAME_2 (replaces B_GIFRAME_1, sent back: 0x00A00C80 kept its row-local model): the five STLport helpers of vector<CGraphicInfoFrame> take their callers' spellings on the shared header, and every ??_GCGraphicInfoFrame copy becomes retail's

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row edits;
`logs/B_GIFRAME_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 463a48d975. Gated at 865693f0c3: `KIT_B_GIFRAME_2_GATES_PASS` (`logs/land_check.log`).
**REVIEW** (main / A): inline-order harnesses (R-B2-4, ruled in B2's ANSWERS.md), one add-only declaration opt-in in a shared header, binder ports.

**Problem.** The selves 0x00A004D0 / 0x00A00750 / 0x00A00840 / 0x00A00A90 / 0x00A00B20 were non-template `std::` overloads on row-local models while
their callers bind the STLport 4.6 template spellings (split_unknown). On engine/CGraphicInfoFrame.h each grades (RELOCATION_)MATCH, but every
object that copy-constructs a frame also emits the generated `??_GCGraphicInfoFrame@@UAEPAXI@Z`, and HEAD already had two variants of it.

**Retail evidence.** Retail 0x00A009A0 (vtable 0x0129C878 slot 0) expands the member release in place and stores no vptr of its own class:
`push esi ; mov esi,ecx ; mov ecx,[esi+8] ; test ecx,ecx ; je ; dec [ecx+4] ; jne ; mov eax,[ecx] ; call [eax+4] ; mov [esi+8],0 ; mov ecx,esi ;
call ~CBaseClass ; test [esp+8],1 ; ...`. The destructor is compiler-generated: Ego_r.pdb and FableWin.pdb list `~CGraphicInfoFrame` with
`onemethod attr=107 compgen=1` (`plan4_lane/p4a/vft1/pdb/msf.py` + `meth.py '^CGraphicInfoFrame$'`). HEAD 0x00A00F50's copy is comdat_cmp equal to
the retail bytes; HEAD 0x00A00C80's (row-local model) and 0x009FDB80's (placeholder model, no release at all) differ from it.

**Measurement (B2 k80/src, lane cl 13.10.3077, /O2 /Oy /W3; ??_G of the 0x00A00750 candidate against 0x00A00F50 / retail).**
| variant | ??_G |
|---|---|
| default header (dtor `{ Release(); }`) | calls `??1?$CIVCountedPointer@VCFrameData@CGraphicInfoFrame@@@@QAE@XZ` out of line: DIFFERENT |
| FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT | out of line: DIFFERENT |
| ..._DTOR_DIRECT_CLEAR (forceinline member dtor) | member inlined but `??1CGraphicInfoFrame@@UAE@XZ` called out of line: DIFFERENT |
| ..._RELEASE_MEMBER + CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES | out of line: DIFFERENT |
| one-level dtor shaped like 0x00A00F50's local model | out of line: DIFFERENT |
| user-declared (forceinline) `~CGraphicInfoFrame() {}` | all inlined, but stores the vptr (retail does not): DIFFERENT |
| unused inline / static function destroying a frame | DIFFERENT |
| **unchanged header + one emitted non-inline function before the instantiation that copies and destroys a frame** | **IDENTICAL** |
VC7.1 expands the member destructor in the generated ??_G only when the destructor was instantiated before it, as in retail's
vector<CGraphicInfoFrame> TU (0x00A00F50's `x_copy`). Hence the harnesses below; no header body changes.

**Harnesses (owner decision 2026-12-19 "compiler-generated destructors land in their implicit form", CX1_DEFDTOR_1; precedent emission harnesses
0x00458111 / 0x004554C6 / 0x00A009A0; R-B2-4 answer).** One strong, uniquely named, non-retail function per row that emits ??_G, marked
`// Fidelity: scaffolding, not retail`, which only copies and destroys a frame, placed before the row's code. New strong externals with no retail address:
- `?DestroyGraphicInfoFrameCopy_00A004D0@@YAXABVCGraphicInfoFrame@@@Z` (row 0x00A004D0)
- `?DestroyGraphicInfoFrameCopy_00A00750@@YAXABVCGraphicInfoFrame@@@Z` (row 0x00A00750)
- `?DestroyGraphicInfoFrameCopy_00A00C80@@YAXABVCGraphicInfoFrame@@@Z` (row 0x00A00C80)
- `?DestroyGraphicInfoFrameCopy_009FDB80@@YAXABVCGraphicInfoFrame@@@Z` (row 0x009FDB80)
No kit row keeps a row-local model. The rows 0x00A00840 / 0x00A00A90 / 0x00A00B20 / 0x00A00ED0 construct no frame and emit no ??_G (no harness).

**Rows (8).**
- Selves (respelled, DESCRIPTIVE `one-source:caller-binding`, no PDB set has them: grep -F 0 in egor / fablewin / egod_carved):
  0x00A004D0 `__uninitialized_fill_n<CGraphicInfoFrame*, unsigned int, CGraphicInfoFrame>` and 0x00A00750 `__uninitialized_copy<CGraphicInfoFrame*, CGraphicInfoFrame*>`
  (RELOCATION_MATCH; existing fastcall opt-ins FABLE_RETAIL_GROUP_REMAP_PASS29 / FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26; + harness);
  0x00A00840 `__copy_backward`, 0x00A00A90 `fill`, 0x00A00B20 `__copy` (MATCH; frame assignment through the existing FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN).
- Copy rows (spelling unchanged, HAND.tsv `owner sp sp -`):
  0x00A00C80 vector<CGraphicInfoFrame>::_M_insert_overflow: row-local CGraphicInfoFrame / CIVCountedPointer / std models replaced by the header
  (explicit instantiation of the protected member, existing fastcall opt-ins GROUP_REMAP_PASS29 / UNINIT_COPY_FALSE_FASTCALL_PASS26; RELOCATION_MATCH, LEAFEQ) + harness;
  its ??_G now IDENTICAL.
  0x00A00ED0 vector<CGraphicInfoFrame>::erase: row-local CGraphicInfoFrame / std models replaced by the header (RELOCATION_MATCH, LEAFEQ); its HEAD `__copy` pick-any
  copy called an undefined operator= (DIFFERENT from retail 0x00A00B20), now IDENTICAL. In band, not on B_LIST (itself split_unknown via 0x009FEBC0's local FrameArray spelling: unchanged).
  0x009FDB80 CGraphicInfoFrame::CGraphicInfoFrame() (Ego_r / FableWin `??0CGraphicInfoFrame@@QAE@XZ`): placeholder model (pad + SZeroed) replaced by the header
  through the new opt-in below, + harness; RELOCATION_MATCH, LEAFEQ. In band, not on B_LIST.

**Names (copy rows).** The 0x00A00C80 and 0x00A00ED0 leaf spellings are in no PDB name set (grep -F 0 in egor / fablewin / egod_carved): DESCRIPTIVE.tsv adds both (`one-source:caller-binding`), 7 lines in all.

**Header opt-in.** engine/CGraphicInfoFrame.h, STATICBLOCKS_TEXTURE_HELPERS branch: `#ifdef FABLE_RETAIL_CGRAPHICINFOFRAME_CTOR_DECL` / `CGraphicInfoFrame();` /
`#endif` (guarded, default-off, add-only, declaration only; defined only in 0x009FDB80's TU). Build `--headers`: 365 includers of 10 headers, 1 differ = 0x009FDB80 (kit row).

**Pick-any check.** All 8 new objects plus HEAD 0x00A00F50 and 0x00A016F0, pairwise (tools/pa.sh, comdat_cmp): every shared COMDAT IDENTICAL, including
every `??_GCGraphicInfoFrame@@UAEPAXI@Z` copy (= retail 0x00A009A0), except two HEAD debts of 0x00A016F0 (vector<CGraphicInfoFrame>::resize, row-local model, not
touched): its `??_7CGraphicInfoFrame@@6B@` has a second slot `?v001@CGraphicInfoFrame@@UAEXXZ` (2 entries v 1) and it defines `??0CGraphicInfoFrame@@QAE@XZ` pick-any
against 0x009FDB80's strong definition, both exactly as at HEAD (0x009FDB80 already defined it strongly). Listed for A: 0x00A016F0 port onto the header.
Landed ??_G row 0x00A009A0 still sits on its local non-polymorphic model (spelling `QAE`, rtti_conflict): unchanged, listed for A.

**No-home booking.** NOHOME_BOOK.tsv books `??_GCGraphicInfoFrame@@UAEPAXI@Z` at addr:00a009a0 (vftable 0x0129C878 slot 0, reached by each leaf through the stored table; gate step 5 grades the copy against it).

**Gate.** Step 6b: 0 clashes, 0 HEAD debt; step 7b owner link: LNK2005 symbols or definers gained 0 (the four harness symbols included); step 8: moves 6 expected 6.

**Link items cleared (group 2 wrong binding).** 0x00A004D0, 0x00A00750, 0x00A00840, 0x00A00A90, 0x00A00B20.

**Home changes.** None (each self is the pick-any home of its instance; callers' copies stay, IDENTICAL).

**Rows touched that are in band, not on B_LIST.** 0x00A00C80, 0x00A00ED0, 0x009FDB80 (copy rows above). Out of band: none.

**Moves.** EXPECTED_MOVES.tsv: the five selves split_unknown -> agree_descriptive; 0x00A00C80 agree_std -> agree_descriptive (its new descriptive line); 0x00A00ED0 stays split_unknown (0x009FEBC0's local FrameArray spelling).

**Left.** 0 lines.

## Landing
- Queue subject: `land: the five STLport helpers of vector<CGraphicInfoFrame> (0x00A004D0 .. 0x00A00B20) take their callers' spellings on the shared header and every ??_GCGraphicInfoFrame copy matches retail, 8 rows, 6 tracker moves`
- Body: `Five selves become explicit instantiations on engine/CGraphicInfoFrame.h; the copy rows 0x00A00C80 / 0x00A00ED0 / 0x009FDB80 drop their differing ??_G / __copy copies (erase and the default constructor move onto the header through the add-only FABLE_RETAIL_CGRAPHICINFOFRAME_CTOR_DECL declaration); four inline-order harnesses (scaffolding, R-B2-4) make VC7.1 expand the compiler-generated destructor in ??_G as retail does.`

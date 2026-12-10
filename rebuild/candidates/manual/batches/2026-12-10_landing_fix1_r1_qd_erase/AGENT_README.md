# run r1_qd_erase (agent FIX1, 2026-12-10): 0x009E15E0 std::vector<CQuickDrawTriInfo>::erase(first, last), DIFFER(99v99) TCC_FAIL -> RELOCATION_MATCH PASS

**Needs at landing:** row source + test replaced at their existing paths (rows/rebuild/...); catalog relabel (relabel.tsv:
`TextureCache_MoveAndCleanup` -> `std::vector<CQuickDrawTriInfo>::erase`); self respell (SELF_SYMBOLS.tsv); TABLE_CHANGES 3 adds (the row's own
callees, witness 009e15e0). No header change (both opt-ins already exist: FABLE_RETAIL_STLP_COPY_NOINLINE in stlport/fable_containers.h,
FABLE_RETAIL_CQUICKDRAWTRIINFO_COPY in engine/CQuickDrawTriInfo.h). No descriptive line, no catalog flag, no T3 pull. Base: wt_BEH69 = main c9feb40cdc.

## The row was a real DIFFER, not a grading artefact (verified)
NF388 class B said the payload leaf names no symbol. True (leaf `TextureCache_MoveAndCleanup`), but the object has one function, and graded
with its own symbol (`Erase`) the HEAD source still differs on real instructions (q.py: `first` loaded after the pushes, ebx/ebp swapped,
loop compare register). So the fix is a re-author, not a Leaf line.

## C++ spelling
STLport 4.6 `vector::erase(iterator, iterator)` from the shared stlport/fable_containers.h, explicitly instantiated for CQuickDrawTriInfo
(engine/CQuickDrawTriInfo.h). Retail calls the random-access `__copy` COMDAT 0x009DE940 (landed, `std::__copy<CQuickDrawTriInfo *, ...>`) out of
line and homes the empty tag in the live `first` slot: that is the header's FABLE_RETAIL_STLP_COPY_NOINLINE (visible noinline body; the
same reason the matching row 0x00440D70 gives). The implicit ~CQuickDrawTriInfo gives CTexture::Uninitialise (inline ~CTexture) then
~CWideString, retail's order. First compile matched (1 grade).

## Name
Ego_r.pdb 0x00B342B0 and FableWin.pdb 0x030E6E90 name `vector<CQuickDrawTriInfo>::erase(first, last)` (Dinkumware iterator spelling; the PC
build is STLport, so the mangled symbol is the STLport one). The landed caller CRenderManager2D::Render2DDrawList 0x009DA9F0 already binds
the new self symbol to 009e15e0 (reloc_bindings), and its earlier RELOC_NAME warnings (pending/2026-11-03_linux_hand73x) came from the
stale catalog label this run relabels.

## Not clean / inferred
- Tracker move (EXPECTED_MOVES.tsv) is inferred, not simulated.
- Ownership: no claim found (grep of candidates/manual/pending; only old naming notes of the caller 0x009DA9F0). No git run.
- The new test models nothing locally: it includes the row and defines the three out-of-line callees (operator=, Uninitialise, ~CWideString).

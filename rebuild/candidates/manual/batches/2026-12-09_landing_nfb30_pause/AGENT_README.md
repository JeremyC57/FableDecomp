# run pause (agent NFB30, 2026-12-09): ?SourcePause@CSalOpenAL with its only caller (2 rows; first slice of the platform class cut)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; add-only: 24 lines added, 0 removed or changed; one new default-off macro
`FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE`), TABLE_CHANGES 1 delete + 1 add, relabel 1, DESCRIPTIVE_NAMES 1 (replaces the style line of
0x00C72560 by address), self_symbols lines by the lander (0x00C72560 has none today). No catalog or T3 change; HAND_TABLE_CHANGES is empty.
Base: wt_BEH69 = main at 3174c50683. Independent of run calc (no shared row); run play stacks on this run's header.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C72560 | `?SourcePause@CAudioContext@@QAEXK@Z` -> `?SourcePause@CSalOpenAL@@QAEXI@Z` | self onto engine/CSalOpenAL.h (m_pSourcePause +0x74 through the header's GetALProcAddress); the one-line row-local platform struct is gone |
| 0x00C727B0 | `?Stop@CSalOpenALVoice@@UAE_N_J@Z` (unchanged) | calls `GetOpenAL().SourcePause(m_uiVoice)`; the row-local CAudioContext / g_AudioContext model is gone |

After the run 0x00C72560 has one name. It is the first platform member besides B's ALGetProcAddress to sit on the real class.

## Name (one source: inferred, not proven)
SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj carries `?SourcePause@CSalOpenAL@@QAEXI@Z` as an inline COMDAT with retail's instruction
sequence (75 bytes both, 27 / 27, 0 structural, 1 layout-only: the router flag +0x100 v +0x104; bounded to the catalog length), and the
SDK body of `?Stop@CSalOpenALVoice` relocates to it and to `?g_OpenAL@@3VCSalOpenAL@@A` at the site where retail calls 0x00C72560 on
0x0143BDB0 (evidence/SDK_RELOCS.txt, SDKCMP.txt). callers.py: 0x00C727D5 is the only retail call site. Basis `one-source:gamecoda-sdk`.
The parameter type (unsigned int) comes from the SDK symbol only.

## Header (B's engine/CSalOpenAL.h; add-only, default off; tell account B)
New macro `FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE`:
- declares `void SourcePlay(unsigned int); void SourcePause(unsigned int);` after ALGetProcAddress (declarations only);
- inside B's `FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26` + `FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31` layout, names the two entry-point
  slots `m_pSourcePlay` (+0x6C) and `m_pSourcePause` (+0x74) in place of bytes of `Opaque060`, in both branches of B's
  `FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31` (B's lines are untouched: the new lines wrap them in `#ifdef ... #else ... #endif`).
  The macro needs those two B macros; without them the declarations exist but the slots do not.
SourcePlay is declared here already (the member and its slot are used by the stacked run play); no row of this run uses it.
No macro is retired. Proof: logs/ppid.txt (19 includers `same`), evidence/B_ROWS_REGRADE.txt (16 of 16 PASS in a sandbox root).

## Landing caution
engine/CSalOpenAL.h includes "CodaEnvironment.h" by same-directory lookup: a TU that includes an overlay copy of it **directly** makes cl
spin under Wine (I hit this in my own after-sandbox on a first version of row 0x00C72560 and killed my cl / vland processes; nothing else
was touched). Both rows of this run now reach the header through engine/CSalOpenALVoice.h and grade under FABLE_HDR_OVERLAY (GRADE_new_*).
Landed includers that include it directly (0x00C4DE00, 0x00C71870, 0x00C4D9B0) must be regraded with the header installed at its path.

## Tables
- Census before the delete (evidence/CENSUS.txt): `SourcePause` occurs in the two run rows (rewritten), their two standalone tests
  (unchanged), and as an unused declaration inside the shared one-line row-local struct of five other landed rows and their tests
  (0x00C56150, 0x00C561A0, 0x00C575F0, 0x00C57640, 0x00C725B0): declared, never called, so no relocation and no binding. No witness to move.
- 0x00C72560 no longer references `?GetProcAddress@CAudioContext@@QAEPAXPBD@Z`; it references B's `?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z`
  (bound, witness 0x00C71870). The stand-in line's witness is 0x00C558A0: nothing to delete.
- 0x00C727B0 references `?g_OpenAL@@3VCSalOpenAL@@A` (bound by B) in place of `?g_AudioContext@@3UCAudioContext@@A` (witness 0x00C72AF0).

## Not clean / inferred
- The name rests on one source (the SDK). The test of 0x00C72560 is the HEAD standalone test and still spells its local model
  `CAudioContext::SourcePause`; unchanged, PASS.
- 0x00C72560 is compiled in a TU that includes the voice header (SDK: the inline is emitted from SalOpenALVoice.obj; retail's copy sits
  among the voice functions). That placement is inferred from address order, not proven.
- 0x0143BDB0 and 0x00C4D740 still carry two spellings each (other stand-in users remain); 0x012B8C18 is untouched.

## Gates
evidence/GATES.txt (all pass; land_check pre stops only at the open claim).

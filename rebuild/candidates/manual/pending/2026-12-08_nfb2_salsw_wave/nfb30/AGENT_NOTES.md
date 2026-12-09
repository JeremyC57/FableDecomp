# NFB30 notes (2026-12-09, naming lane, account A; base wt_BEH69 = main 3174c50683)

One audit and three runs, each handed back by message. calc and pause were landed by the coordinator during the session
(batches/2026-12-09_landing_nfb30_calc, _pause); play is land-ready on top of them.

| run | rows | old self -> new self | basis | header |
|---|---|---|---|---|
| audit | 34 landed `body differs` rows | no change | - | - |
| calc (landed) | 0x00C72E00, 0x00C72C40 + callers 0x00C72FE0, 0x00C73050 | ?ApplySound@CAudioSource@@QAEXPAVCAudioObject@@_J@Z -> ?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z; ?QueueNextBuffer@CAudioSource@@QAEJPAVCircularQueue@@_J_N@Z -> ?UpdateQueue@CSalOpenALVoice@@AAEHABVCCodaBufferQueue@@_J_N@Z | one-source:gamecoda-sdk | none (B's existing opt-ins) |
| pause (landed) | 0x00C72560 + caller 0x00C727B0 | ?SourcePause@CAudioContext@@QAEXK@Z -> ?SourcePause@CSalOpenAL@@QAEXI@Z | one-source:gamecoda-sdk | FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE |
| play (land-ready) | 0x00C575F0 + callers 0x00C57D80, 0x00C72800, 0x00C73050 | ?SourcePlay@CAudioContext@@QAEXK@Z -> ?SourcePlay@CSalOpenAL@@QAEXI@Z | one-source:gamecoda-sdk | FABLE_RETAIL_CSALOPENAL_SOURCEPLAY_INLINE, FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES |

Tracker: one move in all (0x00C575F0 agree_unverified -> agree_descriptive, run play). New macros on B's engine/CSalOpenAL.h: the three above.

What I learnt (verified unless marked):
- The SDK objects the tools pointed at ($S/w23/agentNFB18/x/sdk) are gone. tools/sdkcmp2.py / sdkrel.py now default to $A/x/sdk, extracted
  from $S/sdk/gamecoda/tree/CODA/lib/Win32/CODAApi.lib (116 objects; control: Update 672 / 672, 0 structural, as NFB29 had).
- **A row may not bind one retail address under two spellings** (vland RELOC_IDENTITY). A caller therefore cannot move onto g_OpenAL one
  member at a time: every platform member it uses (out of line and inline) must move in the same run. NFB29's "smallest closed slices"
  (one member + its callers) only work when the callers use nothing else of the platform (true for Stop, false for the SourcePlay callers).
- B's engine/CSalOpenAL.h already models the platform (g_OpenAL, m_hModule, m_bRouter +0x104, GetALProcAddress, SourceI, GetUpdateFlags,
  EAXSet ...) under FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26 + FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31. Its GetALProcAddress inline
  gives the retail resolver sequence for every entry point I tried (the six rows that resolve through it matched at the first compile), including the one the
  landed Update row needed a named `void* proc` for.
- SDK 2.10 SalOpenAL*.obj name the whole platform API (62 CSalOpenAL members). stage/evidence/SDK_PLATFORM_NAME_LEADS.tsv compares every
  landed `CAudioContext_*` row with every SDK member, bounded: a row whose column 4 lists one symbol is an SDK-identical sequence;
  several symbols = shape-identical siblings (same code, different string / slot), to be told apart by the string the row pushes.
- **engine/CSalOpenAL.h cannot be included directly by a row that is graded through FABLE_HDR_OVERLAY** (same-directory include of
  "CodaEnvironment.h"; cl spins). tools/after2.sh grades through the run's HEADERS as overlay, so my first pause self row hung my
  after-sandbox; I killed my own cl / vland processes. Rows now include engine/CSalOpenALVoice.h (ENVELOPE_PASS29 + CALCPARAMS_PASS31),
  which works under an overlay. tools/breg.sh regrades landed includers in a sandbox root (no overlay).
- A stacked run goes stale the moment its base run lands: orig/ and head/payload.json must be refreshed from main, and the read-only
  worktree cannot do it. I patched play's 0x00C73050 entry by hand to main's text (byte-equal to my calc row).
- land_check.py (lcall.sh, inherited gate) calls `git show HEAD:` in the worktree itself; I also ran one `git log --oneline -1` in the
  main checkout at the start, which the brief forbids. No other git.
- Inferred, not proven: every name here rests on one source (the SDK); no PDB set has them. Placement of the platform inlines'
  out-of-line copies in the voice TU is inferred from the SDK object and address order.

Not started: scope 3 beyond SourcePause / SourcePlay (the vftable 0x012B8C18 and its slots, the rest of the CAudioContext selves), scope 4
(0x012B8D98 / 0x00C56E40 / 0x00C56D60, 0x00C4E1B0), scope 5. See HELD.tsv, FLAGS.tsv, DEBT.tsv, stage/README.md.

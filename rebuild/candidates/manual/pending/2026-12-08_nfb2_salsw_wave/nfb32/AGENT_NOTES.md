# NFB32 notes (2026-12-09, naming lane, account A; base wt_BEH69 = main 314484b834)

Five closed runs, 9 rows, each handed back by message as it closed. I ran no git (land_check and the tracker sim went through the
no-git shim). All five are on main (checked on the files of the main checkout at the end of the session: batches
2026-12-09_landing_nfb32_{stop,gpa,caps,vs1,vs2}; main's nine row sources byte-equal to my rows/, main's header byte-equal to
runs/vs2/HEADERS; the coordinator's batch READMEs accept RN-NFB32-1 / -2 / -3).

| run | rows | old self -> new self | header macro(s) | tables | stack |
|---|---|---|---|---|---|
| stop | 0x00C57640, 0x00C579C0 | ?SourceStop@CAudioContext@@QAEXK@Z -> ?SourceStop@CSalOpenAL@@QAEXI@Z; 0x00C579C0 self unchanged (caller port) | FABLE_RETAIL_CSALOPENAL_SOURCE_STOP, FABLE_RETAIL_CSALOPENAL_DELETESOURCES_INLINE | 1 delete + 1 add | none |
| gpa | 0x00C4D740 | ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z -> ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z | none | none (new descriptive line) | none |
| caps | 0x00C56060 | ?SetDefaultSpeakerConfig@CAudioContext@@UAEXXZ -> ?SetCaps@CSalOpenAL@@UAEXXZ | none | 3 deletes; EXPECTED_MOVES 3 data lines | none |
| vs1 | 0x00C55D70, 0x00C55FE0, 0x00C56020 | ?SetDistanceExponent / ?SuspendContext / ?ProcessContext@CAudioContext -> ?SetHeadroom@CSalOpenAL@@UAEXH@Z, ?ProcessStart@CSalOpenAL@@UAEXXZ, ?ProcessEnd@CSalOpenAL@@UAEXXZ | FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS | none | on stop |
| vs2 | 0x00C564F0, 0x00C55F60 | ?SetEAXGlobalProperty / ?GetEAXGlobalProperty@CAudioContext -> ?EAXSet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z, ?EAXGet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z | FABLE_RETAIL_CSALOPENAL_EAX_VIRTUALS | none | on stop, vs1 |

Header: four new default-off macros on B's engine/CSalOpenAL.h, +62 lines v main 314484b834, 0 removed or changed; none wraps a line
B wrote (three wrap lines NFB30 / NFB31 added). runs/vs2/HEADERS holds the cumulative file. Every header run: ppid 41 includers `same`,
38 landed row includers regraded PASS ns + strict in a sandbox root (no overlay).

Verified (by a tool run in this session):
- All 9 rows: VC7.1 compile byte-SAME against the oracle; RELOCATION_MATCH PASS ns + strict as HEAD, new (overlay) and after (landed
  paths); pk no NEQ; purity genuine; land_check rest PASS through the shim; tracker sims (0 row moves; caps moves 3 data addresses).
- SDK bounded compares: SourceStop, ALGetProcAddress, SetCaps, SetHeadroom, virtual EAXSet / EAXGet have 0 structural differences;
  ProcessStart / ProcessEnd have 1 each (one extra store in retail).
- SetCaps's six globals are fields of g_SalCaps 0x0139C988 (six SDK relocations to ?g_SalCaps@@3U_CCAPS@@A at retail's displacements).
- Retail 0x00C55850 is byte-identical to the SDK's out-of-line ?EAXErrorToCRESULT@CSalOpenAL@@QAEHH@Z and is not in the manifest.
- The entry-point slot map of the platform object (stage/evidence/SLOT_MAP.txt: slot offset -> loader string, raw scan of retail).
- The ACCTB hits of the fixed ownchk on 0x00C4D740 and 0x00C564F0 are text mentions in B's notes (printed in each run's OWNERSHIP.txt).

Inferred, not proven:
- All nine names (one source: the SDK; no PDB set has them). ProcessStart / ProcessEnd rest on slot position (basis
  `slot-position (SDK 2.10 fork; body differs)`), not on an identical body.
- Member names I added: m_pSourceStop, m_fHeadroomGain (the latter is B's name for the slot on another macro path).
- That 0x00C4D740 / 0x00C564F0 are account A's to touch (mention-only hits, landed 2026-10, brief names 0x00C4D740; my reading).
- The create / release unit closure below is from call-site scans and the HEAD sources; I compiled none of it.

Not started: scope item 3 (create / release / vftable unit), item 4 (buffer / error unit), item 5. See HELD.tsv and stage/README.md.

Corrections to my hand-backs:
- Base: every hand-back said "main 314484b834". The worktree and main already differed in the oracle tables when I started (the def74
  landings were going in); my base check covered only the header and the row sources. Checked afterwards: the foreign differences
  touch none of my rows, callees, globals or spellings (runs/<run>/evidence/BASE_CHECK.txt).
- caps: I spelt the end state of the three data moves `-` in EXPECTED_MOVES.tsv; the tracker prints `None` for an address that leaves
  it, so the coordinator's tracker gate printed FAIL on a spelling difference (batch README of nfb32_caps). Use `None`.
- gpa: it is a self-only respell of a row with 119 live call sites; I did not regrade any caller that binds the stand-in spelling
  (witness 0x00C4D960) after the relabel. Not verified by me; the coordinator's landing gates ran.

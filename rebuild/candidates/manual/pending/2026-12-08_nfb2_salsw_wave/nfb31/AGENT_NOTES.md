# NFB31 notes (2026-12-09, naming lane, account A; base wt_BEH69 = main af5aa756af)

Six closed runs, 17 rows, each handed back by message as it closed. All are self-only respells of landed `CAudioContext_*` rows onto
`?...@CSalOpenAL` (B's engine/CSalOpenAL.h), every one an out-of-line copy of an SDK header inline with no retail caller. None had
landed when I stopped, by my own knowledge at the time; a last check of the main checkout's files (no git) shows runs ool3, src3,
lst3, eaxa and eaxb ARE on main (row sources byte-equal to my rows/, header byte-equal to runs/eaxb/HEADERS, five batch dirs
2026-12-09_landing_nfb31_*, the two rewitness lines in reloc_bindings.tsv). Run alc2 is not: its base is main's present state.

| run | rows | old self -> new self | header macro(s) | tables |
|---|---|---|---|---|
| ool3 | 0x00C575A0, 0x00C725B0, 0x00C576E0 | ?GetSourcei / ?SourceRewind / ?SourceUnqueueBuffers@CAudioContext -> ?GetSourceI@CSalOpenAL@@QAEXIHPAH@Z, ?SourceRewind@CSalOpenAL@@QAEXI@Z, ?SourceUnqueueBuffers@CSalOpenAL@@QAEXIIPAI@Z | FABLE_RETAIL_CSALOPENAL_SOURCE_OUTOFLINE | none |
| src3 | 0x00C57500, 0x00C72510, 0x00C88050 | ?DeleteSources / ?Sourcef / ?Sourcefv@CAudioContext -> ?DeleteSources@CSalOpenAL@@QAEXIPAI@Z, ?SourceF@CSalOpenAL@@QAEXIHM@Z, ?SourceFv@CSalOpenAL@@QAEXIHPAM@Z | FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS | none |
| lst3 | 0x00C560F0, 0x00C56150, 0x00C561A0 | ?Listener3f / ?DistanceModel / ?GetString@CAudioContext -> ?Listener3f@CSalOpenAL@@QAEXHMMM@Z, ?DistanceModel@CSalOpenAL@@QAEXH@Z, ?GetString@CSalOpenAL@@QAEPAEH@Z | FABLE_RETAIL_CSALOPENAL_LISTENER_API | none |
| eaxa | 0x00C558A0, 0x00C558F0, 0x00C73380 | ?EAXSet / ?EAXGet / ?EAXSetSource@CAudioContext -> ?EAXSet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z, ?EAXGet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z, ?EAX3SetSource@CSalOpenAL@@QAEHIIPAXI@Z | FABLE_RETAIL_CSALOPENAL_EAXSET_OUTOFLINE, _EAXGET_OUTOFLINE, _EAX3SETSOURCE_OUTOFLINE | 2 rewitness (HAND_TABLE_CHANGES) |
| eaxb | 0x00C55940, 0x00C56250, 0x00C56590 | ?EAXGetGlobal / ?EAXSetGlobal / ?EAXSetListener@CAudioContext -> ?EAXGetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z, ?EAXSetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z, ?EAX3SetGlobal@CSalOpenAL@@QAEHIPAXI@Z | FABLE_RETAIL_CSALOPENAL_EAXGETGLOBAL_OUTOFLINE, _EAXSETGLOBAL_OUTOFLINE, _EAX3SETGLOBAL_OUTOFLINE | none |
| alc2 | 0x00C55A10, 0x00C55A60 | ?IsDeviceExtensionPresent / ?GetDeviceString@CAudioContext -> ?IsALCExtensionPresent@CSalOpenAL@@AAE_NPBD@Z, ?GetALCString@CSalOpenAL@@AAEPAEH@Z | FABLE_RETAIL_CSALOPENAL_ALC_QUERIES | none |

(Full old symbols are in each run's RESULTS.tsv.) Basis of all 17 names: `one-source:gamecoda-sdk` (SDK 2.10 COMDAT, same instruction
sequence bounded to the row length; where SDK siblings share the shape the DESCRIPTIVE_NAMES line states the discriminator: the string
the row pushes and the slot it caches into). Tracker: no move expected (all 17 are agree_descriptive before and after).

Header: twelve new default-off macros on B's engine/CSalOpenAL.h, +106 lines, 0 removed or changed; runs/alc2/HEADERS holds the
cumulative file. Six of the macros wrap lines B wrote (four inline members, two opaque-byte lines). Every run: ppid 24 includers `same`,
21 landed row includers regraded PASS ns + strict in a sandbox root (no overlay).

What I learnt (verified unless marked):
- The cut by caller has a large self-only fringe: 24 of the 52 landed platform rows have no retail E8 / E9 call site (out-of-line copies of
  inlines, or vftable-only slots); 17 of them moved here as self rows with no table delete, the other 7 are the vftable-only slots
  0x00C55D70 / 0x00C55F60 / 0x00C564F0 / 0x00C55FE0 / 0x00C56020 / 0x00C56060 / 0x00C56A40. stage/evidence/PLATFORM_CALLER_TABLE.txt.
- What is left is tied together: GetError / CheckError join six callers (about 17 rows as one unit), and the create / release / vftable
  unit hangs on 0x00C4D9B0 (listed as B's) through ?Release@CAudioContext and Reset (F-NFB31-4, RN-NFB31-3).
- The inherited ownership check was vacuous on its acctB leg, and the stacked tracker sim dropped the stack's descriptive lines; both
  fixed in my tools (F-NFB31-2, F-NFB31-3).
- B's header lays the entry-point table out under nested opt-ins; my macros work on one macro path only (F-NFB31-5, RN-NFB31-2).
- I ran no git. land_check (the only gate tool that shells out to git, by a grep of recheck.py / vland.py / pk_all.py / the witness sim /
  the tracker driver) ran through the no-git shim (file answers from the worktree), as did the tracker sim.
- After the last run all 17 rows were compiled once more against the cumulative header (runs/alc2/HEADERS): 17 of 17 byte-SAME.
- Correction: my first GATES.txt for eaxa / eaxb misnamed the pk EQ symbols (F-NFB31-8); fixed in my run dirs after those runs landed.
- Inferred, not proven: all 17 names (one source, the SDK; no PDB set has them); the SDK parameter types (unsigned int / int / const GUID*
  in place of the old unsigned long / long / const void*: same bytes); the slot member names I added (m_pDeleteSources, m_pListener3f,
  m_pGetString, m_pDistanceModel, m_pIsALCExtensionPresent, m_pGetALCString, m_pDevice) are descriptive.
- Not verified by me: the SDK leads for rows I did not touch (stage/README.md quotes nfb30's leads file), and that the six runs still
  apply if main moved after af5aa756af.

Not started: scope 1's caller sets (SourceStop + 0x00C579C0; the buffer / error unit; the 0x00C4D740 self), scope 2 (vftable 0x012B8C18),
scope 3 (0x012B8D98, 0x00C4E1B0), scope 4. See HELD.tsv, DEBT.tsv, FLAGS.tsv, RULINGS_NEEDED.tsv, stage/README.md.

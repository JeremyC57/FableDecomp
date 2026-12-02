# NEW 0x00C604E0 CEAXListener::CEAXListener(EAXVERSION): gates (WM4EAX round 3, 2026-12-02)

**Oracle length is 1093, not 1104.** UNMATCHED_ROWS gives `length_estimate` 1104, which counts the 11 int3 pad bytes after the `ret 4`.
A 1104-byte oracle grades `DIFFER(1093v1104)`; that was this lane's first grade, and the cause was the oracle length, not the source.
auto-re-candidates.tsv has no line for 0x00C604E0, so the landing must write the length as 1093 (FLAGS.tsv).

Landing order: UNITS/EAX first (land_all / land_scripted; units 00c4e2f0 and 00c52840, configuration B under ruling R-WM4EAX-1; apply
its relabel.tsv before any strict stage), then this row with verify_and_land **straight after**. The row has no header change and does
not depend on the unit's sources. Its object is the same with or without the unit, and the grades below hold on top of it.

All grades re-taken in round 3 at the current HEAD (after the wfr3-C08 landing, 02:49-02:50Z, no landing marker; a post-C07 pass read the same).

| gate | result |
|---|---|
| vland non-strict | RELOCATION_MATCH PASS (evidence/final_grades.txt, GRADES_LOG.tsv) |
| vland strict (HEADERS+LEAF+RELOCS) | RELOCATION_MATCH PASS on the repo, and RELOCATION_MATCH PASS on the UNITS/EAX relabel shadow (the unit applied) |
| test | PASS. It is the wfm2 test, unchanged. It is R-WFM4-1 form already: the row body pasted verbatim, compiled on engine/CEAXListener.h, real class, test-local GUID values and a CodaFree stub. It runs two EAX versions on 0x5a / 0xa5 prefilled storage, checks every field the ctor writes, and checks that untouched fields stay as they were. Mutations `m_dwFlags = 0x2a9` and `eax4FXSlot[2].lLock = 1` both FAIL (rc 1; re-taken by the verifier, source unchanged since). |
| name_gate, repo tables (HEAD) | FAIL (1): the self splits against binder 0x00C4E2F0's `??0CProgress_00c4e2f0@@QAE@J@Z`. This is the blocker, reproduced (evidence/name_gate/r3repo_00c604e0.txt). |
| name_gate, on top of UNITS/EAX (configuration B: HEAD tables + all 7 UNITS/EAX TABLE_CHANGES + relabel shadow, UNITS + NEW DESCRIPTIVE) | **PASS**. DESC self, OK `??_7CEAXListener@@6B@`, 3 DEBT lines for the EAX GUID data symbols (agree_unverified landed spellings) (evidence/name_gate/r3B_00c604e0.txt) |
| purity (crawl/purity.py) | genuine (row and test); no `__asm` / `naked` / `_emit` / `volatile` |
| pk_all `--leaf` | `# leaf ??0CEAXListener@@QAE@W4EAXVERSION@@@Z`. EQ `??1CCodaObjectBase` 0x00C3C830; EQ `??_GCEAXListener` 0x00C60AD0 (given with `--addrs`); NOADDR `??_GCCodaObjectBase`, `??0CCodaObjectBase`. All are n/n. 0 NEQ |
| definer link | 0 added (sets X -> A and A -> B in ../UNITS/EAX/evidence/link; the 00c52840 object is in both). The NEW object is in both sets. The two landed definers of its symbols (0x00C3C830 Any, 0x00C60AD0) are in the census; the verifier re-took it after wfn4-N2 with 0 added. |
| tracker | By stage (../UNITS/EAX/evidence/tracker/moves.txt; expectations written first): after UNITS/EAX, 00c604e0 standin -> agree_unverified (only the binder's spelling); after NEW, agree_unverified -> agree_descriptive (EXPECTED_MOVES.tsv here). 0 new splits at every stage. Land NEW straight after UNITS so the DESCRIPTIVE line follows the binder's spelling at once. |
| T3 | no T3_PORT_QUEUE line names 0x00C604E0 or any of its relocation targets (0x012B9340, 0x012B9438, 0x012B9468, 0x012B94B8). The nf404 line names 0x00C3C830, a pick-any copy address only (T3_PULL.tsv) |

Names: the self is a GameCODA SDK 2.10 symbol, defined by both CODAApi.lib and CODAApiDbg.lib (EAXListener.obj). WM4EAX re-read it with llvm-nm,
and CodaEAX.obj's CreateEAXListener calls it. No PDB set names it, so it gets a DESCRIPTIVE line (DESCRIPTIVE.tsv). The vtable
`??_7CEAXListener@@6B@` is agree_std. The GUID data spellings are the landed ones.

At landing, close the wfm2 hold of 00c604e0 in `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv` (line 322 at 02:46Z; match by content).

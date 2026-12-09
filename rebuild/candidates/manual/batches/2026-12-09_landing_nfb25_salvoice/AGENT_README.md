# run salvoice (agent NFB25, 2026-12-09): the CSalVoice implicit-member unit -- 0x00C596A0 `??0CSalVoice`, 0x00C3E4B0 `??1CSalVoice`, 0x00C596C0 `??_GCSalVoice`, 0x00C3F450 `?IsCreated@CSalVoice`

**Needs at landing (R-NFB24-5): T3 line nf370 narrowed to 0x00C3F600.** T3_PULL.tsv is header-only; the nf370 line becomes (tab-separated, one line):

`nf370	0x00C3F600	0x00C3F600	coordinator hold 2026-11-24 (propagated label, NF372: ten libpk/CODA addresses share it); identity: the row grades ??0C3DAnimationUtil@@QAE@XZ but stores the non-RTTI vtable 0x012B5CD0 after base 0x00C5B1A0; Ego_r C3DAnimationUtil is 4 B with no base; generated "repeated body shape" name; no retail reference (catalog already descriptive CVtable_012b5cd0). 0x00C596A0 left this line 2026-12-09: it is ??0CSalVoice@@QAE@XZ (SDK COMDAT, run nfb25 salvoice, R-NFB24-5)`

HAND_TABLE_CHANGES is empty. CATALOG_CHANGES has 3 lines (CompilerFlags gain /EHsc).

Base: wt_BEH69 = main at cf7522be6d. Stacks on nothing; shares no row with another open run. 4 rows, all ACCEPT; orig/ and head/payload.json equal that HEAD.

| row | self (old -> new) | change | grade new / after (ns, strict) |
|---|---|---|---|
| 0x00C596A0 | `??0C3DAnimationUtil@@QAE@XZ` -> `??0CSalVoice@@QAE@XZ` | respelt onto engine/CSalVoice.h; base ctor call spells `??0CCodaObject@@QAE@XZ`; flags + /EHsc | RELOCATION_MATCH PASS / PASS (HEAD strict failed) |
| 0x00C3E4B0 | `_Forward` -> `??1CSalVoice@@UAE@XZ` | thin row: `#include` of the 0x00C596A0 source | RELOCATION_MATCH PASS / PASS |
| 0x00C596C0 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAX...@Z` -> `??_GCSalVoice@@UAEPAXI@Z` | thin row: `#include` of the 0x00C596A0 source | RELOCATION_MATCH PASS / PASS (HEAD strict failed) |
| 0x00C3F450 | `?IsCreated@CSalBaseVoice@@UBE_NXZ` -> `?IsCreated@CSalVoice@@UBE_NXZ` | class corrected; test re-pointed | MATCH PASS / PASS |

## Why four rows and not one (verified)
- The brief names 0x00C596A0 only. Its TU must emit `??_7CSalVoice@@6B@`, and with it VC7.1 emits the class's implicit destructor and deleting
  destructor. Retail has both next to it: 0x00C3E4B0 is `jmp 0x00C4CF40` (`??1CCodaObject`), 0x00C596C0 is the deleting destructor that calls
  0x00C3E4B0 and `_CodaFree`, and it is slot 0 of the vftable 0x012B8F78 that 0x00C596A0 stores. Both were landed stand-in rows with no
  self_symbols line and no reloc_bindings line (as target or witness). Leaving them out would put the pick-any copies' names beside the
  stand-in selves (two names per address), so they are rows of the cut.
- Slot 6 of 0x012B8F78 is 0x00C3F450, landed as `?IsCreated@CSalBaseVoice@@UBE_NXZ` (R-NFB18-1, slot-position). It is in the **base** table
  (with `?IsSoftware@CSalVoice` 0x00C3F430 and `?Is3D@CSalVoice` 0x00C3F440 in slots 4 / 5), so the function is CSalVoice's own and the header
  emits that slot as `?IsCreated@CSalVoice@@UBE_NXZ`. One name per address needs its self to follow. Only the class changes; the member name
  stays the slot-position guess (same basis). **This corrects a name accepted in R-NFB18-1: see RULINGS_NEEDED R-NFB25-1** (shipped as the
  correction; the alternative is to hold the whole run, because the vftable slot cannot bind otherwise).
- Cut closure (R-NFB4-2), by address: 0x00C596A0 has no retail caller (callers.py: 0 sites) and no table line. 0x00C3E4B0 has two retail
  references: the call in 0x00C596C0 (a row here) and the `jmp` in unwind funclet 0x012151E0 (a thin row of the CSalBaseVoice destructor
  0x00C3F3D0, whose stand-in TU spells it with an unbound stand-in: no table line, nothing to move; it binds when the dtor unit lands).
  0x00C596C0 and 0x00C3F450 are referenced by vftable slots only. No landed row TU references `?IsCreated@CSalBaseVoice@@UBE_NXZ` or emits a
  voice vftable: every landed source that includes a CSal*Voice / CSalPlatform header (80 files) was compiled and its symbols read; the only
  hit is 0x00C3F450 itself.
- Ownership: none of the four is in UNMATCHED_ROWS.tsv or in a `batches/*acctB*/rows.txt`; T3_PORT_QUEUE names only 0x00C596A0 (nf370).

## Names and SDK comparison (evidence/SDKCMP.txt, sdkcmp2 + sdkrel)
SDK 2.10 CODAApi.lib Release SalBaseVoice.obj defines all three COMDATs:
- `??0CSalVoice@@QAE@XZ`: 18 bytes / 7 instructions, no structural or layout difference from retail 0x00C596A0; relocations `??0CCodaObject@@QAE@XZ`, `??_7CSalVoice@@6B@`.
- `??1CSalVoice@@UAE@XZ`: 5 bytes, `jmp ??1CCodaObject@@UAE@XZ`, as retail 0x00C3E4B0.
- `??_GCSalVoice@@UAEPAXI@Z`: 30 bytes / 11 instructions, same as retail 0x00C596C0 except the first call's target: the SDK (no C++ EH) calls
  `??1CCodaObject`, retail calls 0x00C3E4B0. VC7.1 reproduces both: without /EHsc the row TU gives the SDK form (and no `??1CSalVoice`),
  with /EHsc retail's. Hence the three CATALOG_CHANGES lines (the first witness pass, on catalog flags, read NOT_REPRODUCED for
  `??1CSalVoice` -> 00c3e4b0; with the flags it reproduces).
All four names are descriptive (`one-source:gamecoda-sdk` x3 + the vftable; `slot-position (SDK 2.10 fork; body differs)` for 0x00C3F450). No PDB set has them.

## Form of the constructor row (debt D-NFB25-1; inferred part marked)
Verified: the natural TU, `CSalBaseVoice::CSalBaseVoice() { m_ffParams = 0x80000000; }` on the staged headers with CSalVoice fully implicit,
emits `??0CSalVoice`, `??1CSalVoice`, `??_GCSalVoice` and `??0CSalBaseVoice`, each byte-equal to retail 0x00C596A0 / 0x00C3E4B0 / 0x00C596C0 /
0x00C59BA0 (evidence/IMPLICIT_MEMBERS.txt, NATURAL_TU_probe.cpp). Inferred: that this is how retail got them (the SDK object has the same set).
0x00C59BA0 cannot be respelt before the held ctor unit, so this run defines the constructor through an opt-in,
`FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR` (`public: CSalVoice();`), in row 0x00C596A0 only; the destructor and deleting destructor stay implicit.
When 0x00C59BA0 lands as `??0CSalBaseVoice`, row 0x00C596A0 should become a thin row of that TU and the opt-in be retired.

## Header (HEADERS/engine/CSalVoice.h, add-only; logs/ppid.txt: 118 includers same, control 00c596a0 DIFF)
- `FABLE_RETAIL_CSALVOICE_PURE_SLOTS` (with the existing FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS): every virtual but IsSoftware / Is3D / IsCreated
  is pure, as retail's table 0x012B8F78 (`__purecall` in slots 1-3 and 7-16). Inside it, `FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER` (R-NFB4-1)
  picks Create / Release / SetBuffer for the derived tables; no row uses that yet (it does not change CSalVoice's own table).
- `FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR`: no declared destructor.
- `FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR`: the declared constructor (above).
The default branches are textually unchanged; no landed file defines any of the four macros. Controls 00c3e4b0 / 00c596c0 read "same" only
because they include the landed-path source of 0x00C596A0, which is HEAD's file in both trees; 00c3f450 is "same" by design (existing opt-in only).
The emitted `??_7CSalVoice@@6B@` has retail's 17 slots (evidence/IMPLICIT_MEMBERS.txt).

## Tables
- SELF_SYMBOLS 4 (two are first lines: 0x00C3E4B0 and 0x00C596C0 had none). relabel 4.
- TABLE_CHANGES 2 adds: `??_7CSalVoice@@6B@` -> 012b8f78 (witness 00c596a0), `??1CSalVoice@@UAE@XZ` -> 00c3e4b0 (witness 00c596c0). No delete:
  no table line has any of the four rows as target or witness at HEAD.
- DESCRIPTIVE_NAMES 5 (4 rows + the vftable 0x012B8F78; 0x00C3F450 replaces its line).
- EXPECTED_MOVES 4 (evidence/TRACKER_MOVES.txt shows exactly these; 0x00C3F450 stays agree_descriptive).

## Gates (evidence/)
- grades head / new / after, ns + strict: all four PASS new and after. The STANDIN_LEAF warnings on 00c596a0 / 00c3f450 are the catalog label
  of the payload (relabel.tsv fixes it), as in NFB24's runs. The thin rows grade against an include overlay that maps the landed path of
  0x00C596A0 to rows/00c596a0.cpp (new) and against the rows at their landed paths (after).
- relsym: 6 lines, all `?IsSoftware@CSalVoice@@UBE_NXZ` / `?Is3D@CSalVoice@@UBE_NXZ` "not in PDB sets / bindings": the vftable slots 4 / 5; both
  are the landed selves of 0x00C3F430 / 0x00C3F440 (self_symbols) with no reloc_bindings line because no code references them. 0 vftables unbound.
- pk against main + the run's lines: every non-leaf copy EQ (`??1CSalVoice` / `??_GCSalVoice` / `??0CSalVoice`), 0 NEQ, 0 NOADDR.
- witness (catalog flags + CATALOG_CHANGES): 2 of 2 table lines reproduced; derive suggests nothing.
- purity genuine x4; passchk OK (one test changed, same pass pattern); land_check pre stops at the claim stage only; lcrest PASS with REL=nf370.
- ppid: above.

# Advisor rulings, 2026-12-15 (FableDecomp, FullDecomp at 0669736397)

Read-only review. Nothing in the repo was edited. Measurements were taken under `$S/adv/` (`rdis.py`, a capstone reader of
`$S/dl/game/Fable The Lost Chapters/Fable.exe`) and with read-only Python over repo files. No Codex script was run.
"Two-source" and "one-source" are marked per claim. Owner-level choices are flagged **OWNER**.

---

## Q1. The 2026-11-24 debt rule: g45, g56, and "port the shared destructor"

### Ruling
1. **g45 (0x0065A5BB) landed correctly.** Its copy of HasTC is *not leaf-called* and the symbol was already bound at
   0x004118C0 at HEAD (table witness 0x00488620). EXTRA_RULES 2026-11-21 (pick-any checks, line ~486) already says of that
   case: "Not leaf-bound and bound at HEAD: debt, queued". The 2026-11-24 section is the stricter, leaf-called case; g45 met
   its four conditions as well (comdat_cmp IDENTICAL against 0x0065A41C's HEAD object, two failed probes on record in g49,
   every leaf-called copy EQ, `// Pick-any:` + T3 line). The coordinator cited the 2026-11-24 section where the 2026-11-21
   clause was the closer fit, but the outcome is the same under either. Keep it; no revert. (GOTCHAS R1 / R10 are about copies
   with no retail home and are *not* the basis here: HasTC has a bound home.)
2. **The rule extends to respells and header ports of landed rows.** The word "new" in the 2026-11-24 title describes the first
   case, not the reason. The reason is stated in the section itself: "the row's copy is the one the linker can already pick", so a
   hold "never ends and buys nothing". That reason does not depend on whether the row had a catalog entry before. g56 should not
   have been refused on the word "new". It may land once the four conditions are *measured* (see actions; g59 proved "same copy" by
   lengths only, and condition 1 demands object identity).
3. **"Port the shared MovieBase destructor so every emitter gives retail's body" is not an available fix in a one-row TU.** The
   retail bytes have the shape of the compile-order / inline-budget class (below). EXTRA_RULES 2026-12-08 makes that
   classification conditional on a trace, and no trace exists for 0x00EB5D50, so I state it as "has the shape of", not as
   proven. Either way the copy waits: for a non-forcing text if one is found, or for object mode if its Gate 0 ever passes
   (it is unproven today). It must not be attempted with another row device.

### Evidence
- Retail 0x006E7B80 (66 B) expands the PImp release inline (`dec [eax]` ... `call [eax+4]` ... `call 0xBFE9BC`) and tail-jumps to
  0x0099A430 (read from the exe). Retail 0x00EB5D50 calls 0x006E7B80 three times (0xEB5F1A, 0xEB618B, 0xEB61AA) **and** calls the
  PImp release 0x006E7AB0 directly twice (0xEB5F55, 0xEB61D3) (read from the exe). So inside one retail TU the release is out of
  line in the leaf and expanded in the destructor COMDAT. A one-row TU with a declaration-only specialisation gives the call
  everywhere (25-byte copy); with the body visible it moves the leaf. Second source: T3_PORT_QUEUE line nf340 0x006E7B80 (NF343:
  "copy-EQ texts ... move the leaf", 134 landed sources carry the decl-only form) and g59 FINDINGS (OUTOFLINE_DTOR:
  DIFFER 1121 v 1185). This is the mixed / budget-path shape EXTRA_RULES 2026-12-08 ("Shared `CCountedPointer<Movie>` dtor
  declaration ... mixed or budget path: HELD for object mode") assigns to object mode once a trace confirms the path.
- The retail bodies themselves are already reconstructed at their homes from the shared header's default text: landed rows
  0x006E7B80 (`CScriptGameResourceObjectMovieBase_..._006e7b80.cpp`, 66 B), 0x006E7BD0, and 0x004118C0
  (`CThing_HasTC_004118c0.cpp`, 58 B). So nothing retail is missing from the tree; the debt is a *second body under one pick-any
  name in non-owner TUs*.
- Retail keeps one copy of a pick-any COMDAT (the first definer in link order); every other TU's copy was discarded and is not
  observable. A non-owner TU's copy that differs from the survivor is therefore not proven unfaithful. What matters for the
  reconstruction is (a) the home row matches, (b) every divergent copy is booked, (c) the final link picks the home copy.
- g56 is cleaner code than HEAD on every axis but the pk count: HEAD's 0x00EB5D50 is built on fake local models
  (`pkhead_00eb5d50.tsv`: `??1CScriptGameResourceObjectBaseDtor`, `??_GCMovieImpPointer`, `?DestroyInline@...MovieBase`, and a
  self without the PDB nesting / access), while the port uses the shared headers and the two-PDB name
  `?DoSayingThankYouToHero@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ`. HEAD already emits a 25-byte
  `DestroyInline` at NOADDR: likely the same body under a made-up name, i.e. existing debt that the port exposes under its true
  name (one-source: lengths only; to be confirmed by the comdat check below).

### Actions
- **A1.1 (kit g56b, now).** Re-run `g59/g56_parked` as a kit with g45's PK_DEBT step. Preconditions, all machine-checked:
  - `comdat_cmp` IDENTICAL (bytes, relocation symbols, COMDAT selection) for **both** `??1CScriptGameResourceObjectMovieBase@@UAE@XZ`
    and `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` against the HEAD object of 0x00D62480;
  - the "no fix" record: g59's OUTOFLINE_DTOR probe plus one more copy-EQ text (generic `~CCountedPointer<MovieBase>` visible, as
    NF343 group 2), both moving the leaf;
  - every other leaf-called copy EQ under both checkers;
  - `// Pick-any:` note in the source; 0x00EB5D50 appended to the nf340 0x006E7B80 T3 line's emitters (and a 0x006E7BD0 line).
  - Report whether HEAD's 25-byte `DestroyInline` equals the new 25-byte `??1` under a rename map (R11). If yes, record the landing
    as "debt renamed, 0 gained".
- **A1.2 (EXTRA_RULES text, now).** Retitle the 2026-11-24 section "a row whose leaf calls a NEQ copy identical to one already
  landed (new row, respell or header port)" and add: "a copy that is not leaf-called and whose symbol HEAD already binds
  is covered by the 2026-11-21 clause (debt, queued); record the comdat_cmp identity for it all the same". No new conditions.
  The extension to respells and ports is this ruling; it is not in the rule text today.
- **A1.3 (shared gate, now).** Move g45's PK_DEBT step from the kit fork into the shared `land_check` with the same proof
  (PK_DEBT.tsv line + comdat_cmp rc 0 against a HEAD emitter + T3 line present). See Q4.
- **A1.4 (do not do).** No new opt-in, pragma or forcing device on `engine/CScriptGameResourceObjectMovieBase.h` to make the copy
  EQ. The 0x006E7B80 / 0x006E7BD0 / 0x004118C0 debt lines stay open. They wait for a later non-forcing text, or for object
  mode if it gets a working form (its safeguard "Bindings and pick-any" compares every COMDAT copy).
- **A1.5 (link-order note).** Add one line to the object-mode design: for every T3 "pick-any debt (copy)" address the home row's
  object must precede the debt emitters in the final link, or the linker keeps the wrong body. This is the real hazard of the
  debt, and it is cheap to gate (the T3 list is the input).

---

## Q2. g63: `std::transform` (STLport) v `std::_Transform` (Ego_r) v `std::_Transform1` (FableWin)

### Ruling
**Keep `std::transform`.** It is the most accurate spelling of what cl 13.10.3077 emitted for retail, and it is the repo's
existing rule. No respell of 0x007896AF / 0x007896E6 / g64.

### Evidence
- Repo rule, already in force: EXTRA_RULES line 18 "Retail STL is STLport 4.x (not Dinkumware): name algorithm rows with the
  STLport spelling, not the propagated Ego_r spellings"; EXTRA_RULES line 13 (owner 2026-10-25: namespace `std`, never `_STL`);
  EXTRA_RULES line 303 (Ego_d `@std@@` names never count: "its STL spellings are not retail's STLport"); GOTCHAS 693 (STLport
  instance names count as agree_std; no descriptive line for a plain `std::` spelling). Landed precedent: 0x0080EC50.
- Measured, weak: the `<algorithm>` on the lane (`$S/wine/vc71/include/algorithm`) has 0 occurrences of `_Transform` and
  defines `transform` directly. But that file is byte-identical to the WinDDK 3790 CRT header (`cmp`), a VC6-era Dinkumware
  text, and `vc71rtm` ships no STL headers, so this is **not** a reading of the real VS 2003 header. From memory (unverified,
  one source): `_Transform` / `_Transform1` are helpers of later Dinkumware releases (VC8 and VC10 era), which would also
  explain why the two PDB sets disagree with each other. Action A2.5 checks it. The ruling does not depend on it.
- Measured: retail RTTI has `@std@@` on 6 names and `@_STL@@` on 0 (my count over the exe; agrees with the owner note).
- Layout: GOTCHAS NF28 line 252 (retail containers 12 B v Ego_r 16 B) shows the PDB builds are another STL.
- What the PDBs do prove and should be kept: the *identity* (it is the transform instance over that iterator / functor) and the
  functor's anonymous-namespace tag for tc_trap.obj. g63 keeps both.

### Actions
- **A2.1.** Close the "owner decision" item in the journal as ruled; no kit.
- **A2.2 (tracker rule, small).** Teach `naming_status` that a PDB `std::_Name` / `_Name1` Dinkumware helper at an address whose
  landed spelling is the STLport public algorithm is an *identity witness*, not a competing spelling (a sidecar
  `rebuild/oracles/stl_dialect_aliases.tsv`: address, PDB spelling, STLport spelling). Then such addresses read agree_std with a
  PDB identity note, and no agent is told "the PDB sets disagree, stop" again.
- **A2.3 (follow-up row).** 0x008099B0 still carries the bare `_Transform` leaf (g63 moved it standin -> agree_unverified).
  Respell it to STLport `transform` on `FABLE_RETAIL_STLP_TRANSFORM_PASS30` in the next naming round.
- **A2.4.** Put the Ego_r / FableWin record names in each row's `// Identity:` comment (they are evidence), never in the leaf.
- **A2.5 (optional, one grep).** On a real VS 2003 install (`D:\Tools\vc71` on the Windows lane), grep `Vc7\include\algorithm`
  for `_Transform`. Absent: record in GOTCHAS that both PDB spellings come from a later library, as a second source.

---

## Q3. The 3,937 never-recorded spellings

### Ruling
**Add them.** The table is the tracker's input; a spelling that landed objects bind and the table lacks is a measurement hole,
and 605 addresses currently read `agree_pdb` that are not. Add in three table-only commits, in this order, each with
`moves == expected file` and a one-time waiver of the "no agree -> split" gate (the split already exists in the objects; the
commit only reveals it). Bytes cannot change: no source, header, catalog or oracle byte file is touched.

### Evidence
- GOTCHAS line 457 (nf101): the table keeps one witness line per (symbol, target) and a naming landing must take binders from
  the exe scan; GOTCHAS line 458: "a line stays while a landed object binds its spelling". Both imply every bound (symbol,
  target) pair belongs in the table. 192 of the 3,937 were *removed earlier* while still bound (removed_in column: c5d905d774 16,
  7c3aa1aace 13, ...), which breaks line 458 as written.
- Census README delta section: 3,308 non-conflicting lines move 2,192 addresses (`NEVER_RECORDED_MOVES_AT_HEAD.tsv`).
- My breakdown of the held set (read-only Python over `NEVER_RECORDED_AT_HEAD.tsv` v `reloc_bindings.tsv`): 616 lines whose
  symbol the table binds at another target, plus 13 lines whose symbol has two targets *inside the list itself* (e.g.
  `??1A@@QAE@XZ` at 0x0099EAE0 and 0x00AC1EE0, `??_7CBase@@6B@` at 0x01231710 and 0x012B3420) = the README's 629 (616 + 13
  checked; anonymous-namespace hash normalisation changes neither number). So the 3,308 of batch A contain no symbol that is
  two-target against the table or against each other. The 616 are several different things:

  | class | lines | what it is | treatment |
  |---|---:|---|---|
  | `_$E<n>` | 393 | per-TU dynamic-initializer names; legitimately one name at many addresses (the table already binds `_$E2` at 3 targets) | add (batch B) |
  | C data symbols | 57 | mostly per-TU `static const` copies (e.g. `_WATER_MESH_VERT_SPAN_COSINE` at 0x0143BAD4 v 0x01436E00) | triage: internal linkage = add; else audit |
  | `??_7T@@6B@` and other vftables | 47 + 42 | local model class `T` / stand-in classes reused across TUs | add; they are stand-ins and feed the placeholder queue |
  | C++ functions / data | 70 | one name at two retail addresses: about 25 stand-in reuse, 3 `const` globals, about 40 PDB-style names | split as below; the PDB-style ones get the identity audit (batch C) |
  | C functions | 7 | same | identity audit |

- The 70 split three ways (my reading of the list; counts approximate). (a) Stand-in name reuse, about 25: twelve
  `?BuildTreeArray@...` AutoTiny stand-ins whose witness is the target itself, and made-up free-function STL stand-ins
  (`?_Push_heap@@YIXPAUSPair@@...`, `?__copy_backward@@YIPAUSElement16@@...`). These are placeholders, not identity questions;
  they go to batch B and the placeholder queue. (b) Three `const` globals (`?g_XAxis@@3VC3DVector@@B` and Y / Z): `const` at
  namespace scope has internal linkage, so per-TU copies at several addresses are legitimate; batch B. (c) About 40 PDB-style
  member or template names at two addresses. These are not bookkeeping. Examples (symbol, bound target, table target): `??1CBaseClass@@UAE@XZ` bound at 0x0099A300
  (witness 0x00994780) where the table has it at 0x0099A2E0, while `??1CCharString@@QAE@XZ` is bound at 0x0099A2E0 (witness
  0x00918150) where the table has it at 0x0099EAE0: two names crossing on one address;
  `SetAsMiddleMouseButtonHeld` / `SetAsRightMouseButtonHeld` swapped between 0x00A03E70 and 0x00A03DC0 by witness 0x00A66C20;
  `ClearAllDecals` / `ClearAllParticles` swapped between 0x00AED140 and 0x00AED1E0 by witness 0x00AEB2D0;
  `?GetWorld@CThing@@IAEAAVCWorld@@XZ` at 0x004C7AB0 v 0x004C7AA0. Retail has no ICF (GOTCHAS 458), so each is either a wrong
  callee hidden by relocation masking (the row "matches" while calling the wrong function by name) or a wrong table line. Either
  way it is a correctness finding about landed rows.

### Actions
- **A3.1 batch A (now): the 3,308 non-conflicting lines.** One table-only commit, witness = the census binder, tracker run before
  and after, `moves == NEVER_RECORDED_MOVES_AT_HEAD.tsv` (2,192; regenerate at the landing HEAD first). Journal the status delta
  as a *measurement correction*, and print the before/after counts in HANDOFF so the drop in agree_pdb is not read as regression.
  Restore the 192 removed-earlier lines in the same commit.
- **A3.2 batch B (now, after A): `_$E<n>` (393), per-TU static data, vftable stand-ins, the 13 `?A0x` lines.** First check the
  tracker's `_$E` convention (R498-2 / `einit_anchors.tsv`) on a 10-line sample so the rule that already closes `_$E` rows keeps
  working; then add. Expected moves file generated the same way.
- **A3.3 batch C (now, parallel; it is an audit, not a table edit): the about 47 PDB-style one-name-two-address lines (about 40 C++ + 7 C functions).** Per line:
  disassemble the witness's call site in retail, decide which of the two targets the name belongs to from two sources (PDB
  neighbour order, vftable slot, body shape), then either (i) fix the witness row's model so it binds the right name (a respell
  kit; bytes identical, relocation symbol changes) or (ii) fix the table line. Output `CALLEE_IDENTITY_AUDIT.tsv` with a verdict
  per line. The swapped pairs (mouse buttons, ClearAll*) are the first kit: they are two-line swaps with obvious tests. Add no
  line of this class to the table until it has a verdict.
- **A3.4 (lander fix, now).** `record_bindings` must write every (symbol, target) pair of the graded function, EH-funclet slices
  included (457 funclet-only spellings were never recorded by design), and must refuse a pair whose symbol the table binds at
  another target unless the symbol class is per-TU (`_$E`, `$S`, internal-linkage data, `?A0x`) or the symbol is a recognised
  stand-in (the tracker's STANDIN patterns, e.g. `??_7T@@6B@`), which it records and flags instead of refusing. Only an
  external-linkage, non-placeholder function or data name at a second target is refused. That turns batch C's class into a
  landing-time gate without contradicting batch B.
- **A3.5 (what the split_fixable moves mean).** 605 agree_pdb -> split_fixable are addresses where *some* landed binder calls
  the function by a non-PDB spelling. The PDB target is known, so they are the cheapest real naming work there is: the fix is a
  respell of the binder (P8 caller ports / P4 / P5a in PLAN2 terms), not research. They enter the head of the queue (Q6 step 2).
  The 598 untracked -> agree_pdb are free wins and need no work. Net effect on "done" is roughly zero; the effect on *truth* is
  large, and every later naming gate (`no new split`) becomes meaningful only after batch A.

---

## Q4. Gate exceptions written into kit `land_check.sh` forks

Process ruling first: **an exception belongs in the shared gate with a machine-checked proof, not in a per-kit fork.** Each of
the forks below is a different script; the next agent copies the nearest one and inherits exceptions it does not know it has.
Action A4.0: fold the accepted ones into `lane_tools/coordinator/land_check.py` behind named input files (VT_ACCEPT.tsv,
PK_DEBT.tsv, HEAD_DUPLICATES.tsv, RENAMED.tsv, HDR_AS_HEAD.txt), each with the proof listed here, and make a kit-local
`land_check.sh` that differs from the shared one a landing stop.

| exception | verdict | leaves unclean / unfaithful code? | action |
|---|---|---|---|
| **g44 VT_ACCEPT** (RETAIL_LONGER at 0x012318C8) | **Sound.** | No. | Fix vtgate2 instead of accepting by hand. |
| **g45 PK_DEBT** | **Sound** (Q1). | No new unfaithful text; books an existing divergence. | Move to the shared gate (A1.3). |
| **g52 HEAD_DUPLICATES** | **Sound as a gate reading, but it is real debt.** | Yes, link-level: 7 CSalOpenAL header inlines are emitted as COMDATs by 2 to 12 rows each while landed owner rows define them strongly. | Owner ports (below). |
| **g57 compare-under-new-name** | **Sound in principle (R11), under-proven.** | No. | Add the byte / reloc proof. |
| **g61 test does not link the row object** | **Accept for now; test debt.** | The row is clean (a thin Option S include). The *test* exercises a pasted copy, so it does not test the landed text. | Rebuild both tests on the unit. |
| **g65 HDR_AS_HEAD** (0x00C62530 / 0x00C621B0) | **Sound** (no regression: HEADER_POLICY at HEAD too). | Yes, pre-existing: row-local CPKVoiceParams / CSoundEventManager models. | Queue header ports. |
| **g65 `reinterpret_cast<CPKVoiceParams&>`** in 0x00C44AB0 | **Not clean. Fix.** | Yes: a cast from a local stand-in to the real type (debt by GOTCHAS nf105). | Port, cast removed (below). |
| **g43 size-pragma header** `stlport/fable_message_event_list_size.h` | **Sound under EXTRA_RULES 2026-11-20 / 2026-11-25; keep.** | Portable (pragmas are ignored elsewhere). It is declared scaffolding, and it duplicates three STLport member bodies as explicit specialisations. | Add a drift check. |
| **g62 `FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY`** | **Established device (77 landed sources use it); accept, but re-measure.** | Portable. Hides a copy instead of explaining it. | Re-measure (below). |

Details and evidence:
- **g44.** Retail bytes at 0x012318C8 (read from the exe): eight code pointers `00447AB0 00447A70 0066EEA0 0066EEE0 0066F6B0
  0066F6D0 00447A80 00447A90`, then `41 00 73 00 73 00 69 00 67 00 6E 00 65 00 64 00 20 00 74 00 6F 00 20 00 58 00 62 00 6F 00
  78 00` = UTF-16 "Assigned to Xbox". The ninth dword 0x00730041 is not a function start (0 hits in
  `rebuild/manifest/functions.tsv`). Two sources: bytes + manifest. **Action A4.1:** vtgate2 ends a retail table at the first
  dword that is not a manifest function start (or interior-row / gap start), and cross-checks the slot count against
  `rebuild/manifest/rtti-vtables.tsv` where the class has RTTI. Then delete g44's VT_ACCEPT line; the gate reads OK on its own.
- **g52.** The README itself counts 2 to 12 HEAD emitters per symbol across the 92 landed CSalOpenAL includers. Adding two HEAD
  emitters to DEFINERS.txt so the baseline link "carries HEAD's own clash" is a correct comparison and hides nothing new. But
  the debt is R-LNK2005-HEADER / R3 (EXTRA_RULES 2026-11-27): strong duplicate definitions that will fail the final link.
  **Action A4.2:** one owner-port kit: the landed owner rows of the seven inlines (SourceI, GetSourceI, SourceStop,
  GetError, SourceF, EAX3SetSource, ALGetProcAddress; `g52/DEFINERS.txt`) move onto the header's in-class body in the nf86 /
  nf88 pick-any form, so owner and includers emit the same COMDAT instead of strong v pick-any. Regrade each owner and every
  includer. Close when a link of the 92 includer objects plus the owners shows 0 LNK2005 for the seven. (I read the README, not
  the 92 sources; the kit's first step is the definer census.)
- **g57.** The README shows only lengths (31 v 30 on both sides). **Action A4.3:** the shared gate's rename-compare must require
  byte equality and relocation equality under the kit's RENAMED / TABLE_CHANGES map between HEAD's copy and the new copy
  (GOTCHAS R11 wording: "equal bytes and relocations under a rename"). Re-run g57's check once with that rule and append the
  result to its log. Separately: the copy is 31 v 30 because 0x009E8C10 is an /O2 TU and the home is /Os; that is a per-TU
  divergence line for T3 (book it under 0x005D8167), not something to hide.
- **g61.** Precedent exists (0x00CB48A0's own R-HOSTMODEL test), so the kit did not lower the bar. But a pasted copy of the unit
  drifts from the unit. **Action A4.4:** rewrite the tests of 0x00CB48A0 and 0x00CB2590 to `#include` the owner unit with the
  fixtures defined before it (file statics are then reachable in the test TU), delete the pasted copy, and keep the direct
  ComposeCandidateLine checks. Low priority, no byte effect.
- **g65 cast.** Retail 0x00C44AB0 (read from the exe) builds the 0x50-byte local exactly as the header documents the inline
  `CPKVoiceParams` constructor: `call 0xC203A0` on the head object, zero at +0x1C / +0x20, `0x3F800000` at +0x24 / +0x28, zero at
  +0x2C, `call 0xC20390` on +0x30, zero at +0x40 / +0x44 (word) / +0x48 / +0x4C. `libpk/CPKVoiceParams.h`
  (FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50 comment, from row 0x00C266E0) lists the same sequence. Two sources: the local *is* a
  `CPKVoiceParams`. **Action A4.5 (now, small kit):** 0x00C44AB0 declares `CPKVoiceParams params;` on the shared header under
  FIELDS_P50, drops `SInputSnapshot` and the `reinterpret_cast`, and calls `Definition->ApplyTo(params, false, false)`; the
  0x00C27BC0 call must then be a member the header declares (unchecked: add the declaration under an add-only opt-in if it
  is missing). Regrade strict. If the port DIFFers after the usual shapes, keep the row as landed and book the cast as nf105
  debt on a T3 line instead of leaving it unrecorded. Same kit or the next: port 0x00C62530 / 0x00C621B0 onto
  `libpk/CPKVoiceParams.h` so HDR_AS_HEAD.txt is empty.
- **g43.** The three rule conditions are stated and measured in the header. Likely root cause (my inference, not measured): retail's surviving
  copies are /Os because the first definer in link order was a size-built TU; the /O2 row's own copy was discarded by retail's
  linker. Scaffolding makes every copy equal, which keeps the final link order-independent; that is a legitimate reason to keep
  it. **Action A4.6:** a check (in `check_portable_spellings.py` or the header-equivalence step) that the three specialisation
  bodies are token-identical to the generic `list` members in `fable_containers.h`, so the two texts cannot drift.
  **OWNER (policy, not urgent):** going forward, prefer booking a per-TU divergence (Q1 form: T3 line + link-order gate) over a
  new scaffolding header per element type, unless the copy is leaf-called. Both are byte-safe; the debt form adds no non-retail
  text, the scaffolding form needs no link-order control. I recommend the debt form for unreferenced copies.
- **g62.** The 137 v 137 NEQ may have been measured before the kit switched the row to `/Gr /Os`. **Action A4.7:** recompile
  0x0078971D without DECL_ONLY under the catalog flags; if the `_M_insert_overflow` copy is now EQ at 0x00788FFC, drop the
  define (the retail header body is visible in retail's TU; fewer devices is cleaner). If still NEQ, keep it and record the
  first differing instruction in the row comment.

---

## Q5. Held rows with a path, and BlockedNode

### 0x00A86B10 `CPhysicsFacesSegmentLeaf::CPhysicsFacesSegmentLeaf(const CArray<unsigned short>&)` — do now (one unit)
- **Identity is settled (two sources).** Retail 0x00A86B10 (28 B) stores vftable 0x0129DEA4 and calls **0x00A87090** with
  `ecx = this+4` (exe). Retail 0x00A870F0 is the 19-byte `CArray<unsigned short>` copy wrapper `push arg ; call 0x00A87090 ;
  ret 4` (exe; bytes also in `rebuild/manifest/manifest-gaps.tsv` line 9295). The table already binds
  `??0?$vector@GV?$allocator@G@std@@@std@@QAE@ABV01@@Z` at 0x00A87090 (witness 0x00F3F890). So the leaf expands the inline
  CArray copy and calls the vector copy; the pick-any `??0?$CArray@G@@QAE@ABV0@@Z` copy the row emits belongs at 0x00A870F0. The
  table line `??0?$CArray@G@@QAE@ABV0@@Z -> 0x00A87090` (witness 0x00A86B30, a row-local CArray whose copy ctor is declared
  only) is **wrong**. A third wrong spelling sits there too: `??0CElement12_00a87090@@QAE@ABU0@@Z` (witness 0x00F3FAA0).
- **Route (GOTCHAS R5, NF390): one unit that deletes the wrong line.**
  1. Re-author 0x00A86B30 on `engine/CArray.h`. g49 tried one shape (DIFF 367 v 409); the pass 28 checklist asks for five
     genuinely different shapes before parking. Shapes to try: (a) `clear()` as STLport 4.6.2's real text, read from the vendor
     source: `erase(begin(), end())` through `__copy_ptrs` / `__copy_trivial`, whose `first == last` arm should fold to
     `_M_finish = _M_start` when the header spells it as the vendor does; (b) `erase(begin(), end())` written at the call site;
     (c) `resize(0)`; (d) the two child arrays declared in the other order / scope; (e) the existing clear opt-ins in
     `fable_containers.h` (lines 1300-1310). Record each with what VC7.1 emitted.
  2. New row 0x00A870F0 `??0?$CArray@G@@QAE@ABV0@@Z` (nf86 / nf88 pick-any form from `engine/CArray.h`), closing the gap.
  3. Table: replace the CArray line's target 0x00A87090 -> 0x00A870F0; respell witness 0x00F3FAA0 off `CElement12_00a87090`.
  4. Land 0x00A86B10 with the Codex text (leaf SAME at 28 B per g49).
- If step 1 fails after five recorded shapes: the unit holds (R5), with the five-shape table committed. No local `std::vector`
  stand-in and no declaration-only CArray copy in 0x00A86B10 (g49 is right that both are out by rule).

### 0x00C64420 `CEAXListener::SetEAX4ContextPrimaryFXSlotID` — do now, in two kits
- Name: the GameCODA 2.10 CODAApi.lib symbol `?SetEAX4ContextPrimaryFXSlotID@CEAXListener@@AAEHU_GUID@@@Z` (one source: SDK;
  the landed `?SetPrimaryFXSlotID@...QAEJ...` is in no source). Use the SDK name, with a `descriptive_names.tsv` line
  `one-source:gamecoda-sdk` (as g51 / g52).
- Kit 1: port caller 0x00C683C0 onto `engine/CEAXListener.h` (strict headers) and respell its call. Kit 2: 0x00C67AE0. It
  carries a strong duplicate body of 0x00C645D0 for the ecx reuse. EXTRA_RULES 2026-11-27 R3.3 gives the route for a
  same-class strong sibling: check the copy equals retail at the owner's address, regrade with the declaration only; if the
  leaf changes, "an Option S unit with the owner, else booked as debt". Option S needs same-object evidence (retail
  neighbourhood / SDK object membership, GOTCHAS nf379), and g59 left this pair as a coordinator call: **coordinator decision**;
  my recommendation is Option S if same-object membership can be shown from the SDK lib, else booked debt.
  Then land 0x00C64420. If kit 2 stalls, land kit 1 and the row, and leave 0x00C67AE0 as the one old-spelling binder with a T3
  line (the address then reads split, honestly).

### 0x00A7A8D0 `CNavQuadTree::Initialise` — do now; one nav family kit, with BlockedNode in it
- Blockers (g49): vtgate2 BAD on 10 slots whose landed rows carry stand-in or wrong-access spellings (0x00A7F2A0, 0x00A7F290,
  0x00A7F2B0, 0x00A75B40, 0x00A77B00, 0x00A76490, 0x00A76B90, 0x00A77A10, 0x00A789F0, 0x00A77CA0), pk NEQ `push_back`
  (194 v 59 at 0x00A84FB0), 2 LNK2005 owners (0x00A76A30, 0x00A75A90).
- Kit N1 (naming, byte-neutral): respell the 10 slot rows to the PDB members the slots bind (names from Ego_r + FableWin via the
  vftable slot order; `??_7CNavNavigableLeafNode` / `??_7CNavQuadTreeNode` are RTTI-named), on `engine/CNavQuadTree.h` and its
  node headers. Kit N2: owner ports of 0x00A76A30 / 0x00A75A90 onto header bodies, and the `push_back` copy (Codex unit
  `respell/00a84fb0`, read as data). Kit N3: the row. Do not touch 0x00A7A0A0 / 0x00A78680 (2026-12-08 ruling stands).

### BlockedNode 0x013D2D2C — do now, as part of kit N1
- **Name: `?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A` (private).** One PDB set spells it (Ego_d PUB32,
  `ghidra_out/egod_carved_names.tsv` line 28758); by the owner's 2026-11-30 rule a one-PDB name is used as proven and noted as
  one. Supporting, not a second spelling: Ego_r and FableWin carry `dynamic initializer for 'CNavQuadTree::BlockedNode'` /
  `dynamic atexit destructor` (undecorated, no access letter) and the static accessors `GetBlockedNode` (FableWin) /
  `SetBlockedNode` (both), which is what a private static with public accessors looks like. Nothing supports the table's `@2`.
  `engine/CNavQuadTree.h` line 5 says "both PDBs identify the private BlockedNode"; I could not confirm that from the name
  sets (no access letter there). The pilot should read the `LF_STMEMBER` access of `BlockedNode` in the Ego_r / FableWin type
  records: if private, the name is multi-source and the one-PDB note goes.
- **Byte risk: none expected; the gate proves it.** It is a data symbol, so only the relocation's symbol name should change. One
  thing can move bytes: a non-member that switches from naming the static to calling the inline accessor. Each such row is
  regraded, and a row whose leaf moves keeps direct access through membership or is held, never forced.
- **How, cleanly:** members of CNavQuadTree use the static directly; non-members use the PDB accessor
  `CNavQuadTree::GetBlockedNode()` (inline, as the header already declares it at lines 11 / 98; FableWin names it, and the header notes retail stores into the static in place), never a
  `friend` that no PDB shows and never `#define private public`. The definition `CNavBlockedQuadTreeNode CNavQuadTree::BlockedNode;`
  in the initializer row 0x012243D0 is legal for a private static. Make the FABLE_RETAIL_CNAVQUADTREE block private like the
  PASS32 block (one declaration, one access).
- **Scope:** 41 landed sources reference it (my grep; RECONCILE says 53 with tests). About 15 of them carry `std::_Rb_tree` /
  `std::map` / `CMatrix4x4` module labels in their file names: a navigation static in an "STL" row means the row label is a
  propagated mislabel. List them in the kit as NAME_FIXES candidates (label_trust.py), do not respell them blind.
- Pilot three files (one member, one node-class user, the initializer), then the rest in one kit with a single table replace
  `@2 -> @0`. Expected tracker move: 0x013D2D2C -> agree_pdb (one set; `ONE_PDB.tsv`).

### 0x00C16580 / class at vftable 0x012B2AB0 — do now (class rename first, then the in-place regrade)
- Evidence: the class derives from `LHA::CCustomDrivers` and overrides `Add16BitDriver` / `RemoveDriver` (both PDB-backed;
  `libpk/CVtable012b2ab0.h`, `engine/LHA_CCustomDrivers.h`; Ego_r has `@STRUCT CCustomDrivers`). The implementing class has no
  name in any PDB set and no RTTI (libpk has none). `docs/re_reference/FABLE_ANNIVERSARY.md` has no mention of 0x012B2AB0 or
  libpk (grep of the document only; its RTTI data was not searched: do that in the bounded search below). The exe's libpk assert strings give the library's naming style: ten file names, all `PKC<Name>`
  (`PKCASyncFileReader.h`, `PKCAutoDelete.h`, `PKCFrallocStatic.h`, `PKCMailbox.h`, `PKCOneShotQueue.h`, `PKCStaticQueue.h`,
  `PKCTRList.h`, ...).
- Caveat on style: the `PKC*` strings name libpk's utility headers only; landed libpk classes also carry other styles
  (`CAmbient*`, `CBankArray`, `CSoundEventManager`), so the prefix is a style guess, not a derivation.
- **Best-guess name: `PKCCustomDrivers`** (the libpk implementation of the LHA interface, in the library's own prefix style).
  `descriptive_names.tsv` lines for 0x00C16580 (`??1PKCCustomDrivers@@...`), 0x00C165A0 (`??0PKCCustomDrivers@@QAE@PAX@Z`) and the
  vftable, basis `style:libpk-PKC-prefix + interface LHA::CCustomDrivers (PDB)`, note "no PDB / RTTI / string name found;
  insufficient naming evidence". Before committing to it, one bounded search (30 minutes): GameCODA SDK symbols and Aeon / FSE
  and the Anniversary RTTI data for a `CustomDrivers` implementer name; if one exists it wins.
- Kit: rename `libpk/CVtable012b2ab0.h` -> `libpk/PKCCustomDrivers.h` across its 7 files; replace the three placeholders
  (`CVtable012b2ab0`, `CHelper_00c09380`, `CSteeringHelper6C`) in 0x00C09380, 0x00C094A0, 0x00C16580, 0x00C165A0; port the two
  HEADER_POLICY rows onto the header; the baked vtable store in 0x00C16580 becomes the class's implicit `??_7` store
  (EXTRA_RULES "typed-in retail addresses"); then the in-place regrade. The current self
  `?ClearAllChildPrimitives@CEnginePrimitiveRenderer@@QAEXXZ` at 0x00C16580 is a propagated label and goes.

### 0x00C22A00 `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` — do now, one libpk family kit
- Evidence (measured): the exe holds `d:\dev\audio\ver_fable_1.5_b\libpk\PKCFrallocStatic.h` at VA 0x012B26FC, and the ctor
  0x00C23C10 loads that address at 0x00C23C83 (`mov edx, 0x012B26FC`) after storing vftable 0x012B3820 at 0x00C23C32. Template
  name: two sources (the string, and this class's own ctor referencing it; g49 reports the same).
  Template argument `PKCTRRedblackNode`: **one source** (the element the allocator serves in the landed red-black tree model);
  register it as descriptive.
- Kit: 0x00C22A00 (dtor), 0x00C23C10 (ctor, now `CEventSubscription_00c23c10`), 0x00C22920 and vftable 0x012B3820 respelt to the
  `PKCFrallocStatic<PKCTRRedblackNode>` family; binders 0x00C22520 (7 local `CBankArray` members) and 0x00C44F80 ported onto
  the family header; table replaces at 0x00C22A00 and 0x012B3820; `descriptive_names.tsv` lines with basis
  `string:libpk\PKCFrallocStatic.h + style` and the one-source note for the argument. `??1CBankArray@@QAE@XZ` leaves the table
  at this address (if a real CBankArray destructor exists elsewhere it keeps its own address).
- Order: after Q3 batch A, so the binder census for the kit comes from a complete table.

### Not ruled (as instructed)
The 13 compile-order rows, 0x007E2A60 and 0x00A7A0A0 stay on owner hold. 0x0070E2A0 / 0x005B9641 (the 44-byte
`~CCountedPointer<C3DSkeletalMorph>` copies v 5-byte forwarders) were not in the question; note only that they are the same
pick-any-divergence class as Q1 and should be re-read under ruling Q1.2 once their homes 0x005BA0F8 / 0x005BA0CC are checked
for landed owner rows.

---

## Q6. The naming queue (7,316 placeholder-only, 6,419 split_unknown, 3,801 split_fixable, 62 split_pdb_multi, 81 rtti_conflict)

This is a delta on the standing plan (`rebuild/candidates/manual/naming/plan2/PLAN.md`, PLAN2). PLAN2's packages, lanes and
gates stay. What changes is the order, driven by the census's object truth, and a tightened best-guess rule.

### What the census adds (measured on `NAMING_WORK.tsv`, object truth)
Counts below are mine, from `NAMING_WORK.tsv` `object_status`. The standin figure there is 6,631 addresses (7,224 by
`tracker_status`), against the README's 7,316 / 7,912; I did not find the reason for the gap (unexplained; ask the census
author before quoting either). The other four buckets equal the README's.

| bucket | addresses | region mix | spelling mix | note |
|---|---:|---|---|---|
| standin | 6,631 | game 3,919 · libpk 1,237 · data 846 · audio/SDK 415 · scripts 211 | placeholder 4,283 · unverified 2,318 | only 57 have a same-scope PDB hint: almost all end as best guesses or agree_std |
| split_unknown | 6,419 | game 4,222 · libpk 834 · data 806 · audio/SDK 449 | up to 2,709 include a `compiler_std`-classed spelling (over-counted, see below) | 913 have a same-scope PDB hint |
| split_fixable | 3,801 | game 3,277 · data 400 · scripts 94 | PDB + unverified 2,155 · PDB + placeholder 1,057 · PDB + std 286 | target known for every one |
| split_pdb_multi | 62 | game 57 | 35 are PDB-only | rulings / fold proofs |
| rtti_conflict | 81 | game 81 | 63 PDB-only · 18 std | identity |

Three facts decide the order: (1) split_fixable needs no research and is 3,277 game-code addresses; (2) a large part of split_unknown
already has an STL / compiler spelling among its names and can close as agree_std by unifying on the STLport spelling
(EXTRA_RULES 18). The 2,709 is an upper bound, not a yield: the tracker classes every `??_7` as a compiler name (GOTCHAS 586)
and any spelling with `@std@@` in a template argument as std (GOTCHAS 630), so a screen must first drop vftables of stand-in
classes and Lionhead templates over std types; (3) libpk + audio/SDK are 2,935 of the placeholder / split_unknown addresses and have exactly two
name sources (the ten `PKC*` assert strings, the GameCODA SDK), so they are a best-guess family job, not PDB work.

### Order
0. **Truth first (no naming yet).** Q3 batches A and B, the lander fix A3.4, and the callee-identity audit (batch C). Until the
   table is complete the `no new split` gate cannot see 2,192 addresses, and naming on top of a wrong callee binding names the
   wrong function.
1. **Identity buckets: rtti_conflict (81) and split_pdb_multi (62).** Smallest, and the only ones where a landed name may be
   *wrong* rather than missing. Method: the g57 identity method, not fold proofs (PLAN2 P3 sampled 0 of 5 and left the lane,
   and retail has no ICF, GOTCHAS 458, so two PDB names at one address means one of them is misplaced). Per address: retail
   neighbour order against FableWin / Ego_r order (0x005D8167: TransferIn sits before its own TransferOut), the callers'
   argument types, and the vftable slot against `rebuild/manifest/rtti-vtables.tsv`. Each ends as one name plus a NAME_FIXES
   line for the displaced one, whose real address is then searched.
2. **split_fixable (3,801): respell the non-PDB binders onto the PDB name.** Cheapest proven wins. Sub-order by row cost:
   - PDB + `compiler_std` (286 + 63 mixed): decide per address whether the PDB name is a Dinkumware dialect name (then the
     STLport spelling wins and the address is agree_std, Q2 / A2.2) or a real Lionhead template; scriptable screen.
   - PDB + unverified (2,155): mostly letters / access / class-move differences on row-local models: PLAN2 P4 / P6 / P5a
     (header-test screen first; 82% on screened rows v 12% unscreened, PLAN2 section 1).
   - PDB + placeholder (1,057 + 225): binder ports onto the class header (P5a / P8).
   Batch by target-class header (PLAN2 RP-7 split below / above `CF`), 30-50 rows a round.
3. **split_unknown with a real STL / compiler spelling (after the GOTCHAS 586 / 630 screen): unify on the STLport spelling.** PLAN2 P10 / P11 / P12. The name is
   decided by the element types of the *callers* (two retail call sites or one call site + the vendor signature, GOTCHAS R6),
   never by the propagated Ego_r label. End state agree_std, no descriptive line (GOTCHAS 693).
4. **split_unknown with a same-scope PDB hint (913) and agree_unverified with one (619).** The hint is a prefix heuristic
   (census README). Per address, prove with a second source (vftable slot, call target in the PDB build, string, ret N v
   parameter bytes: PLAN2 NF553-1 control) and respell; unproven hints fall to step 6.
5. **Placeholder families with outside sources: libpk (1,237 + 834) and audio / SDK (415 + 449).** One family per kit, the
   class named first (as g65, 0x00C16580, 0x00C22A00), then every member and binder in the same kit so no address is left
   half-renamed. Sources in order: GameCODA 2.10 CODAApi.lib symbols (basis `one-source:gamecoda-sdk`), the `PKC*` assert file
   names in the exe, DXUT / DirectShow / EAX SDK sources for the 0xC4-0xCB range, then style.
6. **Everything left (placeholder-only game code ~3,900, data 846 + 806, remaining split_unknown): research once, then
   register a best guess.** PLAN2 P13. Data addresses go with the function family that owns them (a global is named in the
   kit of the class that initialises it), not as a separate sweep.

### Evidence sweep, per address, in this order (stop at the first that gives two sources)
1. The three PDB name sets by *identity*, not by address: `ghidra_out/egor_pdb_names.tsv`, `fablewin_pdb_names.tsv`,
   `egod_carved_names.tsv` (demangling lines only, no `@std@@`). Matching evidence: vftable slot index + class, call-graph
   neighbours already agree_pdb, retail address order v PDB module order, parameter bytes (`ret N`), string references.
   Two sets = proven; one set = proven and noted (`ONE_PDB.tsv`).
2. Retail RTTI (`rebuild/manifest/rtti-vtables.tsv`) for class names and slot ownership; `rtti_bases.py` for bases.
3. PDB type records (`ghidra_out/struct_layouts_egor.tsv`, `fable_types.h`): member names, access, const, which fix the
   mangled letters even where the function record is missing.
4. FSE manifest `refs/fse_api_manifest.json` (933 functions) and Aeon's Lua ports for script-facing API names.
5. Strings in the exe: assert file names (libpk), class-type-name strings (`StatGetClassTypeName`), def names, console
   commands, serialisation tags.
6. SDKs and vendor source: STLport 4.6.2 (std rows), GameCODA 2.10, DXUT ImeUi, DirectShow BaseClasses, EAX, LZO, the VS 2003
   CRT (`libsig`).
7. Fable Anniversary RTTI (`docs/re_reference/FABLE_ANNIVERSARY.md`) for RTTI-less TLC vtables; EgoCore for def / asset
   classes. One source each unless confirmed by layout.
8. Nothing found: best guess.

### Batching so every landing stays byte-identical and passes the tracker gate
- **Unit of work = one retail address's whole binder set**, taken from the exe scan (GOTCHAS nf101), not from the table: the
  self, every landed caller, every vftable emitter. A kit that leaves one binder on the old spelling creates a split by
  construction; either include it or name it in EXPECTED_MOVES with its T3 line.
- **Kits group addresses by class header**, one header in one kit at a time; kits that touch disjoint headers land in any
  order, kits on one header are chained (g62 -> g63 -> g64 form).
- **Gates, all in the shared `land_check` (Q4 A4.0):** strict headers + strict leaf regrade of every touched row *and every
  includer* of a touched header (`recheck.py --with-includers`); objsec / comdat compare HEAD v new by COMDAT symbol under the
  rename map: bytes and relocations equal, only symbol names differ (GOTCHAS R11); pk_all `--leaf` 0 gained NEQ and 0 reach
  flips (PK_DEBT only by Q1's proof); vtgate2 OK; /FORCE link census against every landed definer of each *new* name
  (GOTCHAS nf402 / NF406), 0 new LNK2005; header equivalence (4b) with two scratch include trees; tracker
  `moves == EXPECTED_MOVES.tsv` with no agree -> split move; `descriptive_check.py` clean; behaviour tests PASS.
- **Reduced gates for pure renames** stay as PLAN2 R521-2 says (only when HEAD and new objects are equal under a map over
  undefined symbols). A rename that changes a class (size, vtable, special members) is a port and takes the full gates.
- **Table hygiene per kit:** TABLE_CHANGES lists every replace / delete with its `was:` spelling; a symbol never becomes
  two-target (PLAN2 R525-2; enforced by A3.4); the witness of every surviving line is recompiled at landing.
- **Size:** 30-50 rows per kit for respells, one class family per kit for best-guess renames, never more than one header
  round in flight per header. Re-rank buckets every four round-pairs from a fresh census delta (`tools/final.sh`), because the
  object-truth counts are the only ones that include unrecorded binders.

### The best-guess rule (owner 2026-11-10, 2026-11-25, and this message)
A best guess is allowed only after the sweep above finds no PDB or RTTI name, and it must satisfy all of:
1. **Behaviour.** The name says what the function does, read from its bytes: the member it reads / writes, the virtual it
   overrides, the callee it wraps. Record that one-line reading in the row's `// Identity:` comment.
2. **Sibling style.** Use the style of the class and module it lives in, taken from *proven* siblings: Lionhead engine
   (`C<Class>::<VerbNoun>`, `Get` / `Set` / `Is` / `Has`, `p` / `P` member prefixes as the PDB shows for that class), NScript
   (`CQ_` / `CV_` / `CBH_` script classes, `Main`, `Alloc`, `Init`), libpk (`PKC<Name>`, `PKCTR*` for the tree family), GameCODA
   (`CSal*`, `CCoda*`), STLport (the vendor spelling, which is agree_std, not a guess). Access, constness, calling convention
   and parameter types come from the bytes and the callers, so the mangled name is as close to the original as evidence allows.
3. **Class first.** Never a member guess on a placeholder class: name the class (from its vftable, base, interface, strings),
   then its members, in one kit.
4. **One address, one name, everywhere.** Self, callers, vftable slot, header declaration, catalog Module, oracle name,
   manifest label, labels TSV: all changed in the same kit.
5. **No placeholder shapes.** No address in the name, no `Unproven`, `Unknown`, `Stub`, `_Methods`, `_Calls`, `Slot<N>`,
   `vfunc_N`, `CVtable_`, `CElement<N>`, single-letter classes (`T`), or a name borrowed from an unrelated subsystem
   (`AutoTiny*`, `OnReadFinished` on a vector destructor). PLAN2 RP-4's screen stays the gate, widened with the shapes found in
   the census sample (`?Run@T@@`, `?VecDel@T@@`, `CUnproven*`, `CRetailTree_erase<addr>`, `StdList_Construct_<addr>`).
6. **Registered.** A `rebuild/oracles/descriptive_names.tsv` line: address, symbol, basis (`style:<family>`,
   `one-source:<source>`, `behaviour`), and a note that states plainly "no PDB / RTTI name found; insufficient naming evidence"
   plus what was searched. The tracker then reads agree_descriptive, apart from proven.
7. **Reopened by evidence.** Any later PDB / RTTI / SDK hit replaces the guess through NAME_FIXES; a guess is never defended
   against a source. A guess never overrides a one-PDB name.

### Owner-level choices raised by this review
- **OWNER-1 (Q3):** accept that the tracker's agree_pdb figure drops by about 605 (and gains about 598) when the table is
  completed. It is a truth correction; I recommend yes.
- **OWNER-2 (Q4, g43 policy):** for *unreferenced* pick-any copies that differ only by the TU's optimisation mode, prefer a
  booked divergence + link-order gate over a new per-type scaffolding header. Recommended; existing scaffolding stays.
- **OWNER-3 (Q5):** `PKCCustomDrivers` as the class name for vftable 0x012B2AB0 (best guess, registered). Recommended unless
  the bounded SDK search finds an implementer name.

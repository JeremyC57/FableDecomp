# HP1 (2026-11-29): header ports for the R3 strong definers and the missile unit

All grading used repo tools on a sandbox root, `work/root`. It holds symlinks to the repo, with `rebuild/include` pointing at
`work/inc_new`, a copy of HEAD's `rebuild/include` plus the HP1 edits. `work/inc_head` is an unchanged copy of HEAD, checked equal to the
repo at hand-back. Package scripts were never run. Codex sources and tests are `pkg/rows/<a>/` (checked equal to C31L's payloads).

## Result
- **Items 1 and 2 are done.** All 12 Codex rows (the 11 R3 rows plus 0x008D5AA0) and the 26 ported landed rows in 8 units pass every
  gate.
  - **Unconditional LAND:** 4 Codex rows (00EF5FF0, 00EF5840, 00B079B0, 00642AA0) and 6 units.
  - **LAND pending ruling 1:** three ported rows use new variants of the scaffolding (007E72A0, 00430370, 008D5790). Those rows, their
    units (r3_scripthandle, r3_defclass, missile) and the 8 Codex rows they gate are LAND only if ruling 1 accepts the variants.
- **No landed includers.** `recheck.py --with-includers` over the 26 changed row files lists none: no funclet, Option S or fold row
  compiles them (`evidence/includers_check.txt`).
- **Items 3 and 4 were not started.** They need rulings or a larger header pass (see below and RULINGS_NEEDED.tsv).

## Header changes (`HEADERS/`, `HEADERS.diff`)
- **Two headers, three lines.** In each, an existing `#ifdef X` becomes `#if defined(X) || defined(X_FACTORY)`, with a trailing comment.
  No line is added, so no assert moves (`pin_asserts.py`: 0 pinned, the tree is unchanged).
  - `engine/CQ_BanditCampBossBattleScript.h`: `FABLE_RETAIL_HOSTAGE_GUARD_FACTORY_PASS31` and `FABLE_RETAIL_BANDIT_FORGER_FACTORY_PASS31`;
  - `engine/CQ_BreakSiegeScript.h`: `FABLE_RETAIL_SIEGE_LEADER_FACTORY_PASS31`.
- **Why.** These opt-ins give the factory half (ctor + Alloc) of an existing opt-in that also defines the in-class Main. With it, the
  Alloc row can emit Alloc without also emitting a copy of the Codex row's Main. The other five Alloc headers already had separate
  FACTORY / BODY opt-ins.
- **Equivalence.**
  - `equiv_check.py` was run copy against copy (inc_head v inc_new) over the whole catalog: 57,409 rows, **0 differing**
    (`evidence/equiv/`).
  - Control: a planted typedef at the top of both headers flagged **24 of 24** direct includers (`equiv_control.tsv`).
- **No `__asm`, `naked` or `_emit`** in any header, row or test.

## Item 1: the 19 R3 definers (units r3_*)
Each landed row now includes the shared header body under the opt-in its Codex includer uses. An anonymous-namespace helper marked
`Fidelity: scaffolding, not retail` makes the object emit that body as a pick-any COMDAT instead of a strong definition.

| Body kind | Rows | Device |
|---|---|---|
| Non-template members | 0049C810, 004AEF50, 00403EB0, 00EBF1E0, 00DF06A0, the 8 Alloc rows | nf88 address helper |
| Template member | 00411570 Compare | explicit instantiation (nf80) |
| Explicit ctors | 00CD4450 CTimer, 00434740 C2DBoxI | placement new under `inline_depth(0)` (the landed 0x004371A0 / 0x0041C780 form) |
| Implicit ctor | 0042D910 CDefPointeeBase | placement new under `inline_depth(0)` |

Two constructors needed variants of the precedent forms (ruling asked):
- **007E72A0, the implicit ctor of CScriptGameResourceObjectScriptedThingBase.**
  - A placement new under `inline_depth(0)` makes VC7.1 generate the implicit body at depth 0. It then calls the base and
    counted-pointer ctors instead of inlining them: DIFFER 26v26.
  - The landed form is a 2-element local array instead. VC7.1 builds it through the vector constructor iterator, so it emits the implicit
    ctor out of line with normal inlining: raw-equal.
- **00430370 CParentDefClassBase.** The class is abstract (pure Transfer / Copy / GetSizeofClass), so a placement new does not compile.
  The landed form is a never-instantiated `__declspec(novtable)` derived class whose own ctor is compiled under `inline_depth(0)`.

Gates, per definer, HEAD (non-strict object) v new (`evidence/objcmp`, `rowcheck`, `definer_relpairs_and_pk.txt`):
- every leaf is **raw-equal** to HEAD's;
- the graded symbol is unchanged, and the leaf moves from strong to pick-any;
- the **relocation pairs are identical**, so no binding changes;
- pk_all finds **no NEQ** copy;
- the vftables are OK, with no strong duplicate;
- strict (r449d): **HEADER_POLICY -> PASS / MATCH for 16 rows**. 00411570, 00403EB0 and 00DF06A0 were already PASS.

Other object-level changes:
- **Extra pick-any copies.** These come from the real header class instead of the old local model: implicit dtors, `??_G`, vtables,
  `??_H` / `??_I` (007E72A0), and the CVectorMap / STLport chain (00430370).
  - They are EQ at retail or unbound, NOADDR.
  - Measured against the 12 Codex row objects (`evidence/comdat_vs_includer.tsv` and `_NOTE.txt`): 145 of 154 are reloc-masked byte-
    and relocation-equal to the same-named COMDAT, 0 NEQ.
  - 9 are ABSENT from every Codex includer:
    - 4 CSubDefInfo destroy-chain copies, which the landed 0x00430300 defines by name;
    - `??_H` / `??_I`, EQ at 0x004038C0 / 0x00401400;
    - 3 copies from Codex's own 008D58D0 companion.
- **Removed from the siege port.** 00D1DCC0 dropped four explicit instantiations of Main's map / vector that Codex's 0x00D21B40 source
  carries. Without that, the Alloc row emitted Main's STLport chain.

Link gate (`evidence/link/`, `tools/linkgate.py`):
- **Method.** Per Codex row, /FORCE link of its definers (C31L's definer list, plus the reverse definers of every ported object) with the
  row. Set 0 uses the HEAD objects, set 1 the ported ones.
- **Per row:** the duplicate pairs on the row's own object go from 5/5/5/5/3/1/1/2/5/2/2 to **0 for all 11**.
- **All 11 rows plus all 67 definer objects:** HEAD 45 duplicates, new **3**. All three are existing debt between other landed rows, none of
  them HP1's:
  - `??0CDefClassBase` 00630350 v 0042D9E0;
  - `??0CScriptGameResourceObjectBase` 006E7A60 v 006E70A0;
  - `?MakeOne@@YAPAXXZ` 006E70A0 v 004AB170.
- **Control:** a planted second copy of the 0x00D01630 object adds 3 duplicates.

Codex rows, regraded on the current tree with their own sources, tests and flags, under strict headers:
- all **RELOCATION_MATCH PASS**;
- rowcheck: graded symbol == Leaf, pk 0 NEQ, vftables OK, no strong duplicates against landed rows (`evidence/rowcheck_codex`);
- names: every leaf is in Ego_r and FableWin, or is std / compiler-generated (`evidence/names_pdb.tsv`).

Tracker dry runs (repo stable, `evidence/tracker`):
- rows + units: **0 new splits**, 28 changed (new rows to agree_pdb);
- units alone: 0 new splits. Eight entity vtable targets go to agree_pdb only because trk_sandbox records the unit relocation pairs,
  which are unchanged; land_scripted does not record them, and vland --land of the Codex rows does.

Control grade (advisor): 0x00D01630 without Codex's PhaseOne / CheckForNecklaceAndQuit scaffolding helpers gives **DIFFER(5408v5178)**.
Those inline owners do change Main's bytes (TU inline budget), so the two definer ports are needed. Deleting the helpers is not an
alternative.

## Item 2: 0x008D5AA0 and UNITS/missile
- **The fix.** 0x008D5790 is now the single ReleaseMissile owner: the header's `FABLE_RETAIL_MISSILE_RELEASE_BODY_PASS31` body, emitted
  pick-any.
  - ReleaseMissile is private, so its address is the template argument of an explicit instantiation. Names there are not
    access-checked.
  - The helper's mangled name contains the leaf string. obj_text picks the larger function, so the grade is right
    (graded_is_leaf True), but it is noted.
  - The self is respelled QAE...PAJ -> the PDB `?ReleaseMissile@CCreatureAction_FireMissileWeapon@@AAEXPAPAVCThing@@0AAJ@Z`.
- **The other six companions** are Codex's sources and tests as C31W graded them.
- **Grades:** all 8 MATCH / RELOCATION_MATCH PASS strict (with `/Gr`), and every leaf is raw-equal HEAD v new.
- **Link** (`evidence/link_missile`): HEAD 0 duplicates, new **0**.
  - With Codex's strong 008D5790 in its place, the LNK2005 on ReleaseMissile comes back (negative control: C31W's hold reproduced).
  - A planted copy flags 1.
- **Tracker:** 0 new splits; the 007BED50 split closes.
- **Table:** `UNITS/missile/TABLE_CHANGES.tsv` (2 delete, 3 add) passes `apply_table.py --dry` with 0 misses and no new multi-target symbol.

## Coordinator edits
- **Catalog (missile unit).**
  - `CompilerFlags = '/O2 /Oy /W3 /Gr'` for 008D5790, 007BED40, 007BED50, 008D58D0, 008D5960, 008D61A0 and 008D62B0.
  - PassPattern `007bed40_TEST PASS` / `007bed50_TEST PASS`.
  - Relabel 007BED40 / 007BED50 to `NThingShot::CTCShotDefinitionBase::SetDecapitate` / `SetCanBeDeflected`. The tracker shows
    catalog_standin otherwise.
  - The 008D61A0 / 008D62B0 labels may take `vector<pair<CThing*,CTCSolidToThing*>>`.
- **Self symbols.** Take them from each unit's SELF_SYMBOLS.tsv. Only the missile unit changes any.
- **T3 lines (land_scripted holds an address named in column 2).**
  - `--release-t3 c31` releases the 19 definer lines, but it also releases line 1657 (c31 0x00F3D830, the held stripifier binder).
    Close the 19 lines by hand, or re-tag 1657 first.
  - Other lines name ported addresses: nf326 / nf303 0x007E72A0, nf303 0x00430370 and nf294 0x00411570. They are about stand-in
    *binders* of those addresses, not the self rows, so the port does not answer them. Close or split them.
- **Locks.** HP1 holds the 38 LAND addresses in `$S/w22/nflocks`: the 12 Codex rows, 19 definers and 7 companions. 0042D9E0 and
  00401400 were released (00401400 was compiled only as a HEAD definer object).
- **Order.**
  1. The 8 units (land_scripted), with HEADERS/ first: 00D08E50 / 00D0C2C0 / 00D1DCC0 need the new opt-ins.
  2. `land/payload.json` by vland (12 rows). `land/oracle.tsv` has no bytes column, so re-cut the bytes from Fable.exe at each address
     and length.

## Items 3 and 4 (not done; RULINGS_NEEDED.tsv)
- **0x009D5410.** The inline FreeBuffer copy is row-local, in 0x009D5BF0's own source, not in a header. The fix is three steps:
  1. move that body into `engine/CBankFileAsyncData.h` behind an opt-in;
  2. re-point 0x009D5BF0 at it (object equality to prove);
  3. port 0x009D5410 off its local model onto the header class, as private pick-any with the item-2 access device.

  It is a 2-row unit with a header body. Not started.
- **CUserProfileManager (18 v 17 B).** "Fix the header body" changes an existing inline body that every includer expands. equiv_check
  would list all of them for a VC7.1 recheck. The right spelling has to be found first (/O2 variants against 0x0047CFC2). Not started.
- **0x009897C0 and 0x0054A4F0.** Header-class opt-ins plus a local-model -> header-class port of each row, with r449d. Not started.
- **NF491's 9 header-edit selves.** Each retypes a declaration in a shared header, so equiv lists every includer. Not started.

## Lane notes
- A grade whose payload was built before the row file was edited grades the old text. The first 00D1DCC0 regrade did this; it was
  superseded. Rebuild the payload (mkrow) after every edit.
- `GRADES.tsv` keeps the superseded first tries: 007E72A0 DIFFER (inline_depth form) and 00430370 SRC_FAIL (abstract placement new).
  The final lines follow them.

## NAME_FIXES.tsv
- One line, for 0x0042D9E0. The landed self is `??0CDefClassBase@@QAE@XZ`. The shared header's private ctor `??0CDefClassBase@@AAE@XZ`
  (FableWin.pdb; Ego_r has no copy) is what the ported 0x00430370 emits pick-any, and pk_all finds it EQ at 0x0042D9E0.
- That landed row is also one side of the existing `??0CDefClassBase` LNK2005 debt. A header port of the same shape as these would fix
  both.

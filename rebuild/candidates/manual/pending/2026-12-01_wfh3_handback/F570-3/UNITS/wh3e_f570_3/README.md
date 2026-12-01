# Unit wh3e_f570_3 = F570-3 (WH3E, workflow wfh3; HEAD = current repo copy; tracker base = own sandbox base)

One row, one unit. 0x00814D10 `CPhysicalPrimitiveSphere::GetFirstIntersectionWithFiniteLine` keeps its self and its code bytes. Its row-local
`NBBBMaths::CSphere` view (Radius +0x00, Base +0x04, an inline constructor taking `(float radius, const C3DVector& base)`) gives way to
engine/CSphere.h. A new add-only opt-in, FABLE_RETAIL_CSPHERE_INLINE_CTOR, gives the header's constructor its inline body.
- The constructor is in one PDB set: FableWin.pdb `??0CSphere@NBBBMaths@@QAE@ABVC3DVector@@M@Z` (fablewin_pdb_names.tsv). It is not in
  egor_pdb_names or egod_carved_names, so it is used as proven, with no descriptive line.
- The members match Ego_r.pdb (struct_layouts_egor.tsv `@STRUCT CSphere 16`: Radius float +0, Base C3DVector +4).
- This discharges HEADER_QUEUE line `F570-3 engine/CSphere.h 00814d10` (source: NF570 FOLLOWUPS.tsv F570-3).

## Row
- **0x00814D10** self `?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveSphere@@QBE_NPAVCThing@@ABVC3DVector@@1PAV3@2J@Z`, unchanged.
  rows.txt holds this row only. Source edits (rows/00814d10.cpp v orig/00814d10.cpp):
  - after `#include "engine/C3DVector.h"`: `#define FABLE_RETAIL_CSPHERE_INLINE_CTOR` and `#include "engine/CSphere.h"`;
  - the 8-line row-local `namespace NBBBMaths { class CSphere {...}; }` is replaced by a 3-line comment (header port note);
  - the call site becomes `NBBBMaths::CSphere sphere(centre, GetRadius(thing));`, the PDB parameter order (base, radius). It was
    `(GetRadius(thing), centre)`;
  - NF570's naming comment drops its clause "the header's constructor is out of line ... so the local inline constructor stays".
  - Every other row-local model (CThingDef_Physics, CThing, CThingCreatureBase, NHitLocations::CPhysicalPrimitiveSphere declaration,
    CDefString, CPhysicalPrimitiveSphere) is HEAD's, character for character. `// Leaf:` is unchanged and defined in the new object.
- Retail order (evidence/store_order.txt, read from the new leaf's disassembly, no bytes): the leaf stores Radius first and copies Base second. That is the members' declaration order, which governs the
  mem-initialisers whatever the parameter order. The new leaf is raw-equal to HEAD's and RELOCATION_MATCH against retail.
- Test: unchanged, so nothing is in tests/. It is a standalone model with no engine header, and it passes on both sides (vland behav PASS).
- SELF_SYMBOLS.tsv repeats the unchanged self line that self_symbols.tsv already has.

## Header (HEADERS/, HEADERS_wh3e_f570_3.diff against the current repo copy; add-only: 6 lines added, 0 removed)
- engine/CSphere.h, after `FABLE_STATIC_ASSERT_AT(19, ...)` and before the closing `#endif`, adds:
  - `#ifdef FABLE_RETAIL_CSPHERE_INLINE_CTOR`;
  - 3 comment lines;
  - `inline NBBBMaths::CSphere::CSphere(const C3DVector& base, float radius) : Radius(radius), Base(base) { }`;
  - `#endif`.
- Why the body is out of class: line 20 of the header already declares `CSphere(const C3DVector& base, float radius);`. The queue's in-class
  spelling would have to replace or `#ifdef`-wrap that line (a body change, RHP14-1). An out-of-class `inline` definition after the
  class is purely additive, and it is the same inline function to the compiler (same leaf bytes, same pick-any COMDAT name).
- The macro is new: a grep of rebuild/, tools/ and docs/ finds no `FABLE_RETAIL_CSPHERE_INLINE` before this unit.
- pin_asserts (evidence/pin_asserts.txt): pinned 0. The only assert stays on line 30 (already pinned AT(19)), and the hunk sits after it.
- No new header, so the RHP37-3 census does not apply.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed; mkpair payloads; overlay on the new side only):
  - non-strict: HEAD RELOCATION_MATCH PASS, new RELOCATION_MATCH PASS (behav PASS both);
  - strict: HEAD HEADER_POLICY, new HEADER_POLICY. Not worse: the SHARED_HEADER_AVAILABLE warnings go 4 -> 3 (CSphere gone; CThing,
    CThingCreatureBase and CDefString remain, pre-existing, DEBT).
- **objects** (objcmp/00814d10.txt; work objects, ccl.py /O2 /Oy /W3; the catalog has no extra flags for this row):
  - graded symbol equal; leaf raw-equal and masked-equal, 127 / 127;
  - .drectve EQUAL (drectve.txt);
  - the symbol table differs in exactly one defined pick-any: `??0CSphere@NBBBMaths@@QAE@MABVC3DVector@@@Z` ->
    `??0CSphere@NBBBMaths@@QAE@ABVC3DVector@@M@Z`;
  - undefined symbols are identical. This is not a rename-only row under R521-1, because a defined symbol changes name, so every gate ran.
- **pk** (pk/head.tsv, new.tsv; repo pk_all --leaf=?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveSphere@ --tsv):
  - `# leaf` names the self on both sides, source_a=yes;
  - every copy on both sides is NOADDR, leafref n, reach n (4 / 4). The one gained copy, the ctor, may land (R524-1), and no `--addrs` is
    needed.
- **vftables** (callee/pairs.txt): no `??_7` on either side (witness501s `vftables` [] / []). No slot lines.
- **layout** (layout/spec_wh3e.tsv, LAYMOVE_wh3e.tsv; committed laymove.py r3, --new-inc = overlay): 8 / 8 SAME_OFFSET, all numeric:
  - local NBBBMaths::CSphere v the header's: sizeof 16 = 16, Radius 0 = 0, Base 4 = 4 (= Ego_r.pdb);
  - CPhysicalPrimitiveSphere sizeof 12, BaseName 4, Radius 8;
  - CThing m_pDef 96 (0x60), m_flags 108 (0x6c).
- **definer link** (link/; expectation in link/EXPECT_link.txt, written before the run):
  - set = HEAD objects of 0x00815070 (already defines the gained pick-any ctor spelling), 0x00A58790, 0x00814C70 and 0x00661F90, plus
    0x00814D10 HEAD v new;
  - duplicates 0 -> 0, added 0, as stated;
  - control (+ a planted second copy of the new object): added exactly 1, the self, as stated;
  - unresolved, by unique mangled name: 4 -> 4, diff empty, as stated.
- **callee pairs** (callee/pairs.txt; witness501s grade_src = reloc_identity.check, data references included):
  - both sides RELOCATION_MATCH, 127 bytes, built_sha1 equal, the same 3 offsets (+0x12, +0x3A, +0x73);
  - differential: all SAME;
  - absolute: SELF_EQ for 00814c70 (GetSphereBase), 00661f90 (GetCombatRadius) and 00a58790 (CSphere::GetFirstIntersectionWithFiniteLine).
- **name_gate** (ng/): FAIL(8) -> FAIL(7). Fixed: SHARED_HEADER_AVAILABLE CSphere. The 7 left are all in HEAD (DEBT).
- **table** (table: none; apply_table_dry.txt):
  - reloc_bindings has 0 lines witnessed by 00814d10 (case-blind grep), before and after.
  - The three leaf pairs, re-derived from the new object, are each already tabled under another witness (NF517 duplicates):
    00814ea0, 00815aa0 and 00815070.
  - The gained ctor is not a relocation of the leaf and has no table line.
  - TABLE_CHANGES and HAND_TABLE_CHANGES are header only. apply_table --dry gives {} misses 0, multi-target 21 -> 21 on both.
- **old-spelling census** (census_ctor.txt; HEAD objects of every landed source naming CSphere in code, catalog flags; 0x004428B0 names
  it in a comment only and was not compiled):
  - `??0CSphere@NBBBMaths@@QAE@MABVC3DVector@@@Z` was emitted only by HEAD 0x00814D10, and no table / self_symbols line names it. After
    the unit, no landed object emits it.
  - The new spelling `...@ABVC3DVector@@M@Z` is already emitted by landed 0x00815070 (its own row-local view, same order).
  - 0x00814D90 emits the global `??0CSphere@@QAE@MABVC3DVector@@@Z`, a different class scope, untouched. 0x00814E10, 0x00814F90,
    0x00A58A60 and the 5 header includers emit no CSphere ctor.
- **includers** (includers/, equiv/):
  - The hclosure of engine/CSphere.h is 25 rows (includers/CSphere.txt).
  - equiv real: 0 / 25 differ. Token tree (planted `int` in CSphere.h): 5 rows flag, on 7 lines: 00a17af0, 00a182c0, 00a18b50 (src + test),
    00a58790 (src + test) and 00a58b50.
  - The 20 that do not flag reach CSphere.h only through engine/CPhysicsMesh.h's `#ifdef FABLE_RETAIL_CPHYSICSMESH_FULL_SPHERE_PASS30`
    include, and none defines that macro (includers/reach.txt). 00a58b50's test does not include the header.
  - objeq HEAD v overlay on all 5 flagged rows (census_cc.py, catalog flags, /Gr for 00a58b50): 5 / 5 SYMS_EQUAL SECTIONS_EQUAL
    (includers/objeq_all.txt). None defines the new macro.
- **hash-keyed lists** (hashlists.txt): 0 lines for 00814d10, case-blind, in datum_witnesses, einit_anchors and einit_thunks. No
  HASHLIST_CHANGES.
- **T3** (T3_PULL.tsv; t3/t3_grep.txt over 00814d10, its callees 00814c70 / 00661f90 / 00a58790, its data target 0129ba3c and the ctor's
  FableWin address 024e3b70): 1 line.
  - nf420 3202 0x00891720: pull_and_restore. It names 0x0129BA3C in column 4 only, and that reference is unchanged.
  - 0x00814D10 is in no column 2 / 3, and T3_CLOSED is empty.
- **tracker** (tracker/; EXPECT.txt written first; trkdiff.txt; trkdry.sh: own sandbox base v unit):
  - per-address record compare: 0 changed addresses, 0 NEW_SPLIT, as stated;
  - 00814d10 agree_unverified, and 00814c70 / 00661f90 / 00a58790 agree_pdb, unchanged;
  - the own base differs from lwh2/post_trk at 29 addresses, none of them this unit's four;
  - EXPECTED_MOVES.tsv is header only.
- **land_check pre** (land_check_pre_rundir.txt): screen OK. It stops only at the open `wfh3` claim.

## HOLDS this unit discharges
- None. No HOLDS list names 0x00814D10. COORDINATION_CLAIMS names it only in the closed NF570 claim (c, d).

## Locks / landing
- Lock 00814d10 (WH3E) was taken with the marker absent and is released at hand-back (LOCKS.txt).
- orig/ (source + test) and the header base are cmp-equal to the repo at hand-back (evidence/cmp_at_handback.txt).
- Lands: rows/00814d10.cpp and HEADERS_wh3e_f570_3.diff. There are no table lines. T3: restore nf420 3202. HEADER_QUEUE F570-3: done.

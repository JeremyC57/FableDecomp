# Agent DEF, round one (2026-12-06): def-class `Alloc` factories

## Result
50 rows graded (the pilot 0x0044F644 is not counted; it was re-graded once as a pipeline control in `batches/b0`).
All grades: `vland.py`, `FABLE_ROOT=$S/w23/wt_DEF`, overlay `$A/HEADERS`, `LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1`.

| batch | rows | RELOCATION_MATCH + PASS | held | header opt-ins added |
|---|---:|---:|---:|---|
| b1 (pilot batch) | 10 | 10 | 0 | 5 headers: CCarrySlotDef / CSmashableDef / CActionUseDef `_CTOR_DECL`, CCoopSpiritDef / CShopItemDef `_ALLOC` |
| b2 | 20 | 19 | 1 (0x0045E7B9) | 8 headers (CAIScratchpadDef, CActivateQuestDef, CBossDef, CInventoryDef, CMeleeCombatAbilityDef, CPlayerGuiDef, CSoundDef, CSpecialAbilitiesTurncoatSpellDef) |
| b3 | 20 | 20 | 0 | 20 headers (the CCombatAbility* family, CHeroMarriageDef, CTattooDef, CTargetingDef, CSkyDef, CWeaponDef, CTrapDef, CArmourDef, CObjectFamilyDef, CTrophyDef, CEntitySoundDef, CAppearanceDef, CCombatTypeDef, CMaterialDef, CHeroExperienceDef) |

Final check: all 49 matched rows were regraded together on the final overlay (b1/b3 `vland.log`; b2's 19 in `batches/b2/vland_final_overlay.log`,
since `b2/vland.log` also carries the held row, which no longer compiles with its opt-ins parked): 49 RELOCATION_MATCH, test PASS.
Object check (coordinator note, BEH finding: RELOCATION_MATCH does not compare relocation symbol names for unbound targets): `gen/objcheck.py`
over all 49 objects, output `OBJCHECK.txt`: each object's external symbols are exactly the leaf, `??2@YAPAXI@Z` and the PDB ctor spelling
(`??0<C>@@QAE@XZ`; `??0CAIScratchpadDef@@AAE@XZ`, private in both name sets), its sections are only .drectve / .debug$S / .text / .debug$F,
and the clang-preprocessed row declares the ctor exactly once. 49/49 OK; no row needed a fix. Every opt-in ctor declaration follows an explicit
`public:` (or `private:` then `public:` for CAIScratchpadDef).
Macro collisions: none of the 43 macros I introduced (incl. the 2 parked) is named anywhere in `$W/rebuild/src` or `$W/rebuild/include`.
Every matched object holds exactly three symbols (the leaf `?Alloc@...`, `??2@YAPAXI@Z`, the ctor) and no EH frame: no pick-any copies.
All 50 rows are `tailjmp` rows (`push size; call new; test; pop ecx; je; mov ecx,eax; jmp ctor; xor eax,eax; ret`, /Os,
`#pragma optimize("s",on)`); every one of them is /Os. Only 0x0044C0F0 CThingBaseDef in the pool is /O2 (`add esp,4`).

Held: **0x0045E7B9 COpinionPersonalityDef** DIFFER(22v22): the header gives sizeof 0x58 (`push 58h`), retail allocates 0x54 and
GetSizeofClass 0x00456FB8 returns 0x54. The header comment calls ToleranceToBeingHit +0x54 "retail-proven", which cannot be if the class is
0x54 bytes. A layout fix is not add-only (RULINGS_NEEDED R4). Its two opt-ins are parked in `batches/b2/held/HEADERS/` (with its source, test, payload and DIFFER log), not in the overlay or the b2 payload.

## Recipe (what each row is)
```
// <Class>::Alloc() -- ...                    (line 1)
// Leaf: ?Alloc@<Class>@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail / identity / size / callee lines (callee: ctor address, PDB name sets, ctor kind from the PDB type records)
#define FABLE_RETAIL_CCHARSTRING / _CDEFSTRINGTABLE / _DEF_CLASS_BASE + the class's existing opt-ins + mine
#include "fable_string.h"
#include "engine/<Class>.h"
CDefClassBase* FABLE_FASTCALL <Class>::Alloc() { return new <Class>; }
```
Test: the pilot form (a derived `D` with a ctor counter and `sizeof == alloc size`), printing `<addr>_TEST PASS`.

Header opt-ins (all add-only, declarations only, inserted just before the class's closing `};` in its polymorphic branch):
- `FABLE_RETAIL_<C>_ALLOC`: `public: static class CDefClassBase* FABLE_FASTCALL Alloc();` (the wfE11 form), only where no opt-in declared it.
- `FABLE_RETAIL_<C>_CTOR_DECL`: only the default ctor (precedent: `FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL`, NF355).
- `FABLE_RETAIL_<C>_DEF_OVERRIDES`: the ctor plus the missing `Transfer` / `Copy` / `GetSizeofClass` (the pilot's name). Each override is
  declared only when (a) both PDBs' type records for that class declare it (an override inherited from an intermediate def would invent a
  symbol: the CCombatAbilityAttackBase case) and (b) `ghidra_out/labels_rtti_port.tsv` names the retail vftable entry; the comment cites both.
  Signatures are copied from engine/CDefClassBase.h's pure virtuals.
- `pin_asserts.py` was run after every edit (it respells moved `FABLE_STATIC_ASSERT`s to `_AT(<old line>)`); hdrcheck2 is clean for every
  pre-existing macro in every touched header (HEADERS_TOUCHED.txt per batch). One artifact: engine/CBossDef.h `default=DIFF`, explained in
  batches/b2/HEADERS_TOUCHED.txt (the default path stops at CSubDefClassBase.h's #error, so the assert macro is unexpanded text).

## R1: retail's default ctors are compiler-generated (ruling requested, not blocking)
Repacking the PDBs (`lane_tools/anniv/repack4k.py`, GOTCHAS 2026-11-19) lets `llvm-pdbutil dump -types` read them. The class field lists
show each default ctor's attributes. `gen/pdbcls.py` extracts them; `gen/pdb_summary.tsv` has every pool row (FableWin and Ego_r agree on ctor kind and own
overrides for all 218 classes looked up; NUISystem::CUILocaleGraphicsDef was missed by the namespace-blind lookup):
- 108 of the 126 `tailjmp` rows (one, CUILocaleGraphicsDef, not looked up) and all 93 `inline` rows: `attrs = public compiler-generated` (implicit ctor). Includes the pilot CInventoryItemDef.
- 17 `tailjmp` rows: plain `public` (user-declared): CThingCreatureDef, CCreatureDef, CThingBaseDef, COpinionReactionManagerDef, the nine
  CCombatAbility*Def classes, COpinionPersonalityDef, CPlayerInventoryDef, CAIScratchpadDef (private), CShopItemDef.
Round one follows the brief (declare the ctor; the landed out-of-line copy is the jmp target). Of the 49 matched rows 8 have user-declared
ctors in retail too (CShopItemDef, CCombatAbilityStrafeDef, CCombatAbilityUseProjectileWeaponDef, the four CCombatAbilityBlock*Def,
CAIScratchpadDef); the other 41 declare a ctor that retail's class does not. Every `_CTOR_DECL` / `_DEF_OVERRIDES` comment says which.
Experiment `batches/x1` (evidence only, not a hand-back): 0x00456397 CTextureReplacementDef in the implicit form (no ctor declared) grades
RELOCATION_MATCH: VC7.1 /Os keeps the implicit ctor out of line and jumps to it. But that object also emits about 60 COMDATs (the ctor, the
vftable, `??_G`, STLport vector helpers) that were not compared with retail, and its size pragma sits before the includes (landed 0x00454673
puts it after). The implicit form cannot compile for CCarrySlotDef (its header derives from CDefClassBase, whose default ctor is not
reachable; retail RTTI says CSubDefClassBase). Switching a row later is one `#define` less.

## Deferred (not attempted in round one)
- 14 `CThing*Def` rows: header ownership is contradictory between the briefs (RULINGS_NEEDED R2).
- 11 rows whose landed ctor is the header's own implicit ctor, emitted by a `delete new X` row over the shared header (`gen/ctor_rows.tsv`,
  NEWHARNESS): RULINGS_NEEDED R3.
- 3 rows that need `Transfer` on engine/CCombatAbilityAttackBase.h, a header outside both sets (HEADER_REQUESTS.tsv).
- 0x0044C08A CCreatureDef: two retail branches in its header (`_TRANSFER` and the other); needs a choice of branch.
- 0x00463109 NUISystem::CUILocaleGraphicsDef: not reached. (Its names are in both sets, e.g. `?Alloc@CUILocaleGraphicsDef@NUISystem@@SIPAVCDefClassBase@@XZ`
  and `??0CUILocaleGraphicsDef@NUISystem@@QAE@XZ`; `gen/classify.py` and `gen/pdbcls.py` look names up without the namespace, so they report
  it as absent. Fix the lookup before authoring it.)
- The 70 `inline` rows and the 40 rows with no header: round two.

## Gotchas found (one line each, for GOTCHAS.md if the coordinator wants them)
- A `size_check` left blank in the pool means the header asserts no size: two such rows built the wrong size until the member opt-in was
  defined (CTattooDef needs `_MEMBERS`, else sizeof 0x25; CAppearanceDef needs `_COMPLETE`, else 0x54 for retail 0x78). The grade catches it.
- verify_and_land.py sweeps prepended pragmas on a non-match (`PRAGMAS` list, line ~540: "", "s", "t", "g", then `optimize("",off)`), so the
  /Od-looking disassembly with an EH frame left in lvw/ for a DIFFER row is the last sweep step, not the row as written.
- clang pre-check needs `-isystem $S/wine/vc71rtm/include` (else `string.h` / `new` are missing); `gen/chk.sh` has it and `gen/grade.sh`
  refuses to grade when any row fails it (x1 once sent a clang-rejected row to cl; it exited, but that is the 100%-CPU risk).
- hdrcheck2 writes stubs to `$S/stubinc` by default (outside an agent workspace): pass `HDRCHECK_STUBS=$A/stubinc`.
- `hinfo.py`'s first ctor regex missed `public: CGlobalDef();` on one line; fixed (the clang "constructor cannot be redeclared" caught it).
- A cl.exe compiling `$S/w23/pilot/lvw/00/44/0044f644` (not mine) was spinning at 100% CPU at 00:43; it was gone by 00:55. Left alone.

## Header debt seen (not changed)
- engine/CCarrySlotDef.h and engine/CTattooDef.h derive from CDefClassBase; ghidra_out/rtti_bases.tsv gives both `CSubDefClassBase@0` as the
  direct base (and the pool's family_root agrees). No effect on these bytes.
- engine/COpinionPersonalityDef.h: sizeof 0x58 vs retail 0x54 (above).
- Landed ctor row file `00/45/CHeroCombatDef_CEngineVSConstantLayoutRepeatedMesh_00458aa7.cpp` has a wrong module part in its file name;
  its leaf `??0CHeroCombatDef` and the manifest name are right. Old ctor rows (e.g. 0x006765A0, 0x0044C29C, 0x007ABB30) carry no `// Leaf:` line.

## Names
Every spelling is from the PDB name sets (Ego_r / FableWin) or, for overrides, the RTTI vftable placement plus both PDBs' type records.
One-PDB names (FableWin.pdb name set only; used as proven under the 2026-11-30 rule): `??0CSmashableDef@@QAE@XZ`, `??0CActionUseDef@@QAE@XZ`,
`??0CActivateQuestDef@@QAE@XZ`, the four `??0CCombatAbilityBlock*Def@@QAE@XZ`, and several `Copy` / `GetSizeofClass` of the
CCombatAbility* family (each marked "one PDB" in its opt-in comment). No made-up names. NAME_FIXES.tsv: 0x007ABB30 is
`??0CAIScratchpadDef@@AAE@XZ` (private in both name sets); the landed row emits the public `QAE` spelling.

## Files
- Batches: `batches/b1`, `batches/b2`, `batches/b3` (rows.tsv, payload.json, vland.log, VERDICTS.tsv, HEADERS_TOUCHED.txt, src/, test/,
  cfg.py, HEADERS_snapshot/). The overlay `HEADERS/` holds exactly the 33 headers the matched rows need.
- Tools (`gen/`): `classify.py` (pool triage), `hinfo.py` (the #if context of a class's ctor / Alloc / overrides), `pdbcls.py` +
  `pdb_summary.tsv` (PDB ctor kinds and own overrides), `mkovr.py` (builds an evidence-cited opt-in and inserts it with `hedit.py`),
  `gen_batch.py` (rows + tests + payload from cfg.py), `chk.sh`, `grade.sh`, `handback.py`.

# Round two (2026-12-06, worktree HEAD 56212e9ce1, fresh overlay)

## Result
60 rows graded: 59 RELOCATION_MATCH with the test PASS in the b4/b5/b6 payloads, plus 0x0045C5C1 CThingNoiseDef (also RELOCATION_MATCH +
PASS) parked in `batches/b4/pending_R5/` (RULINGS R5: implicit-form Option S thin row, outside the coordinator's rule (a)). All 59 were
regraded together on the final overlay, and `gen/objcheck.py` passes on every one (`OBJCHECK_r2.txt`, 59/59): only the leaf, `??2@YAPAXI@Z`
and the exact PDB ctor spelling; sections .drectve / .debug$S / .text / .debug$F; the ctor declared once after preprocessing. `.drectve`
holds only LIBC / OLDNAMES (no libcp: rows compile with /D_USE_ANSI_CPP, GOTCHAS 581).

| batch | rows | matched | held | content |
|---|---:|---:|---:|---|
| b4 | 20 | 19 (+1 pending R5) | 0 | pilot 0x0044F644; the 10 tailjmp CThing*Def rows; the CCombatAbilityAttackBase trio; CCreatureDef; NUISystem::CUILocaleGraphicsDef; 4 more |
| b5 | 20 | 20 | 0 | 20 tailjmp rows with a header |
| b6 | 20 | 20 | 0 | the last 8 tailjmp rows with a header + 12 tailjmp rows with no header |

Overlay: 46 headers, 66 new macros (all add-only; none is named anywhere in `$W/rebuild/src` or `$W/rebuild/include`). hdrcheck2 is `=same`
for every pre-existing macro except the known #error-path artifact on engine/CContainerRewardHeroDef.h, measured identical with
`FABLE_RETAIL_DEF_CLASS_BASE` defined (`gen/ppsame.sh`, b5/HEADERS_TOUCHED.txt).

## Choices with evidence
- **Pilot 0x0044F644**: the pilot's opt-in text inserted where the pilot diff puts it (after `_ALLOC`), plus the R1 marker.
- **CCreatureDef 0x0044C08A**: the `FABLE_RETAIL_CCREATUREDEF_TRANSFER` branch (the Codex pass 22 model: original PDB members with the four
  reduced STLport containers at retail offsets, and Transfer declared); the other branch is opaque bytes. `_ALLOC` exists only in the other
  branch, so the new `_DEF_OVERRIDES` block declares Alloc too (with the user-declared ctor, Copy, GetSizeofClass). Size 0xE8 matched.
- **CCombatAbilityAttackBase trio**: `FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER` (the BlockDefBase form; Transfer is the base's own in
  both PDBs' type records, slot 18 0x00452B14). The derived classes are one-line classes, so each opt-in wraps the existing one-line `_ALLOC`
  class (`gen/wrapline.py`: `#ifdef NEW / extended line / #else / original line / #endif`; the original line is kept).
- **CThingNoiseDef 0x0045C5C1** (RULINGS R5): the header defines the ctor inline and the landed unit row 0x0045C5F6 already defines this
  Alloc, so the row is the unit's thin include (as 0x00455EF0 / 0x0045C5DA). A first draft with its own text matched too but emitted the
  ctor, the vftables and `??_G` copies (the coordinator's object check caught it).
- **No-header rows** (`gen/nohdr.py`): the class is declared in the row on engine/CSubDefClassBase.h or CParentDefClassBase.h (pool family
  root = RTTI), Ego_r members typed as Ego_r types them (`std::vector` / `std::map` / CDefString / CCharString / enums), so the retail STLport
  sizes fall out; `FABLE_STATIC_ASSERT(sizeof == retail push)`. Enums with no shared header (EQuakeStrength, EQuakeLength, EClockHandType,
  EIdleStateGroup) are MS forward enums as in engine/CDegradableDef.h.
  Correction after review: EQuakeStrength / EQuakeLength are defined in engine/NCreatureActionEvents.h, so 0x004E3290 CRumbleDef now includes
  it (regraded RELOCATION_MATCH). EIdleStateGroup is only forward-declared elsewhere (CTCIdleScheduler.h, campfire_types.h) and EClockHandType
  nowhere, so those two stay forward enums; each row comment says so. Ctor declared with the R1 marker; Transfer / Copy / GetSizeofClass
  declared (both PDBs' records + RTTI addresses cited in each row).

## Gotchas (round two)
- **Size pragma above an include of `stlport/fable_map.h` does not reach Alloc**: the header ends its own size blocks with
  `#pragma optimize("", on)`, which returns to /O2 (`add esp,4`, 24 bytes for a 22-byte row). Put `#pragma optimize("s",on)` after the
  includes (0x0045DE51, and every no-header row; the landed 0x00454673 does the same).
- **Multi-view headers**: CBrainDef, CSpecialAbilitiesUnholyPowerDef and CHeroSuitDef have a "decl only" / alternate view as their first
  class. The opt-ins must go into the layout view (`_CAIBRAIN_INITGROUPS_PASS26`, the full view, the #else class). The first CBrainDef try
  used the members-less view and built the wrong size.
- **Member opt-ins**: CThingHolySiteDef / CThingVillageDef need `FABLE_RETAIL_CTHINGBASEDEF` (typed 4-aligned base) for 0x80; CFlammableDef
  needs `_FLAMMABLE_INIT_FIRE_POINTS_PASS29` for its full size.
- `_ALLOC` exists only in a non-retail branch for CCreatureDef and CSpecialAbilitiesPhysicalShieldDef: Alloc declared in the new block.
- The pdbcls / classify lookups are now namespace-aware (NUISystem::CUILocaleGraphicsDef).

## Checks after review
- Duplicate strong Alloc: every pool class's `<Class>::Alloc` definition was searched in `$W/rebuild/src/compiled` (all landed rows, includes
  followed). The only hit outside the round-one Alloc rows themselves is CThingNoiseDef (unit row 0x0045C5F6), hence R5. 0x0044F65A (the pilot's
  ??_G thin row) includes the ctor unit 0x0044C108, which defines no Alloc.
- Ctor rows built from the shared header (rescanned following includes): R3's 11 plus CThingNoiseDef; no other graded class.
- No row cites a missing name-set entry; no pool class has a protected default ctor.

## R1 bookkeeping
- `R1_CTOR_FLAGS.tsv`: all 219 pool classes (Alloc address, class, shape, ctor address and its source, Ego_r flag, FableWin flag): 202
  compiler-generated in both, 16 user-declared, 1 user-declared private (CAIScratchpadDef). The two PDBs never disagree.
- `R1_OPTIN_LIST.tsv`: every agent-DEF / pilot opt-in that declares a compiler-generated ctor: 38 in the round-two overlay (all carry
  `// R1: compiler-generated in Ego_r + FableWin`) and 24 already landed from round one, which predate the marker (their comment says
  "mark this default ctor compiler-generated"). DEVIATION from the coordinator's "every opt-in": I did not re-edit those 24 landed headers
  only to add a comment line; R1_OPTIN_LIST.tsv names each (header, macro, class). The list covers opt-ins only: the 12 no-header rows carry the
  marker in the row itself, and rows that use a ctor declaration the header already had are covered only by R1_CTOR_FLAGS.tsv.
- Held per the coordinator's rule (d): every inline row (incl. the 4 inline CThing*Def rows 0x00450B55 / 0x0045948D / 0x00462864 /
  0x004D8D56) and R3's 11 classes. Not reached: 5 tailjmp no-header rows (CEngineLocalDetailGeneratorDef, CSimVoicesDef, COpinionSourceDef,
  CPlayerInventoryDef, CHeroMorphDef; their members are class types with no model yet, or `vector<bool>`).

## Files (round two)
- Batches: `batches/b4`, `batches/b5`, `batches/b6` (rows.tsv, payload.json, vland.log, VERDICTS.tsv, HEADERS_TOUCHED.txt, cfg.py, src/, test/,
  HEADERS_snapshot/; b6/raw/ holds the no-header sources). Overlay `HEADERS/` = the 46 headers these rows need.
- New tools: `gen/autocfg.py` (class branch + missing members), `gen/r2row.py` (autocfg -> mkovr -> cfg line), `gen/wrapline.py`,
  `gen/nohdr.py`, `gen/hdrgate.sh`, `gen/ppsame.sh`, `gen/cfg_common.py`, `gen/objcheck.py <batches...>`.

# runs/rsN (agent BEH23, 2026-12-06): the CThingNoise sub-unit of the 0x004C9030 unit (ctor 0x00838530, thin ??_GCThingNoise 0x00838740, slot-36 respell 0x00838560)

PRIORITY beh23 item 1, the largest sub-unit that leaves no address with two spellings (the whole unit is HELD: `stage/u4C9030/README.md`).
It does not respell 0x004C9030 (rsC): the ctor's base call moves from the made-up `??0CThing@N_004c9030@@QAE@J@Z` onto `??0CThing@@IAE@K@Z`,
which HEAD already tables at 004c9030 (witness 004ca1d0), so 0x004C9030 loses a spelling and gains none. HEADERS/ = engine/CThingNoise.h only
(copied from HEAD, add-only: `logs/HEADERS.diff`, 9 added, 0 removed); every CThing.h opt-in the rows use exists at HEAD.

| address | old self | new self | grade (strict headers + strict leaf, --recheck-landed) | test (registered pattern) |
|---|---|---|---|---|
| 0x00838530 | `??0CThingNoise@@QAE@XZ` (local N_004c9030 model) | `??0CThingNoise@@QAE@XZ` | RELOCATION_MATCH | PASS `00838530_TEST PASS` (HEAD test) |
| 0x00838740 | `?ScalarDeletingDestructor@CThingNoise@@QAEPAXI@Z` | `??_GCThingNoise@@UAEPAXI@Z` (thin row on 0x00838530) | RELOCATION_MATCH | PASS `PASS_00838740` (HEAD test) |
| 0x00838560 | `?DrawPreparePrimitivesForRendering@CThingNoise@@QAE_NH@Z` | `?DrawPreparePrimitivesForRendering@CThingNoise@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z` | MATCH | PASS `PASS_00838560` (HEAD test) |

## Identity
- 0x00838530: `push esi ; push 0Eh ; mov esi,ecx ; call 0x004C9030 ; mov [esi],0x01272EE4 ; mov eax,esi ; pop esi ; ret` (20 bytes).
  Ego_r + FableWin `??0CThingNoise@@QAE@XZ` (user-declared public: the landed `_CTOR` opt-in, R1).
- Retail ??_7CThingNoise 0x01272EE4 (46 slots) differs from ??_7CThing only in slot 0 (0x00838740), 8 (0x00838550 OnCreate), 19
  (0x00838570 WorldUpdate) and 36 (0x00838560 DrawPreparePrimitivesForRendering). The three overrides are Ego_r 0x0082C350 / 0x0082C370 /
  0x0082C360 + FableWin 0x02802980 / 0x02802AF0 / 0x02802AD0, all public virtual (`UAE`). 0x00838550 / 0x00838570 already carry those selves.
- 0x00838740 (28 bytes) = `call 0x004C8310 (~CThing) ; test [esp+8],1 ; je ; mov ecx,esi ; call 0x004C73B0 (??3CThing@@KIXPAX@Z)`. No
  `??1CThingNoise` in any PDB set: the class has the implicit destructor, so the ??_G calls ~CThing directly. Ego_r 0x0082C540 names the slot
  `??_ECThingNoise@@UAEPAXI@Z` (VC7.1's weak alias of ??_G). Thin row = the 0x005297D0 / 0x00529A40 pattern (Option S, ctor-owned).

## Headers
- engine/CThingNoise.h `FABLE_RETAIL_CTHINGNOISE_OVERRIDES` (new, add-only): the three public virtual overrides; no destructor; declarations
  only, no layout change (the pinned `FABLE_STATIC_ASSERT_AT(43, ...)` is unmoved). Not in BRIEF_DEF18.md's set.
- hdrcheck2 (`logs/hdrcheck2.txt`): default=same, every pre-existing macro =same (`_CTOR`, `_CTCSHOTDEFINITIONBASE_COLLISION`, `HEARING`);
  DIFF only on the new `_OVERRIDES`. Includer proof (`logs/incproof_*`): 12 includers, 12 SAME / 0 DIFF / 0 ERR.

## Checks
- **`src/` is load-bearing.** The thin row 0x00838740 reaches its owner through `#include "../src/compiled/00/83/CThingNoise_CThingNoise_00838530.cpp"`,
  which resolves via HOVL=`HEADERS/` to `HEADERS/../src/compiled/...`, i.e. this run's 0x00838530. Without it the thin row compiles HEAD's
  local-model ctor (the baseline 0x005297D0 graded LEAF_MISMATCH that way). Keep `src/` when landing; after landing, HEAD's file is this
  row and `src/` is redundant. No landed row or test includes 0x00838530 / 0x00838560 / 0x00838740 (grep of rebuild/src/compiled, rebuild/tests).
- NF532-4 identity: none of the three new selves is bound at another address or is another row's `// Leaf:`. `??0CThingNoise@@QAE@XZ` is tabled only
  at 00838530 (binder 0x00527380, its Alloc).
- ppcheck (`logs/ppcheck.txt`): the ctor is declared once and defined once; CThingNoise declares no destructor; DrawPreparePrimitivesForRendering
  is declared twice (the CThing base slot and the override).
- vland strict: 2 RELOCATION_MATCH + 1 MATCH, all PASS, no RELOC_IDENTITY. The thin row's `WARN STANDIN_LEAF` is the catalog-name warning
  the landed thin rows 0x005297D0 / 0x00529A40 also carry.
- vtgate2 (with `VTG_EXTRA=SELF_SYMBOLS.tsv`): ??_7CThingNoise 46 slots OK on both objects, GATE2 OK. Without the run's selves slot 36
  reads BAD only because HEAD's self for 0x00838560 is the made-up QAE spelling this run replaces.
- pk_all (`PK_new.tsv`): 0 NEQ on all three objects.
- Relocation pairs (`logs/pairs.txt`): 0x00838530 -> IAE @004c9030, ??_7CThingNoise @01272ee4; 0x00838740 -> ??1CThing@@MAE@XZ @004c8310,
  ??3CThing@@KIXPAX@Z @004c73b0 (already tabled, witness 005298c0).
- TABLE_CHANGES.tsv: delete the made-up `??0CThing@N_004c9030@@QAE@J@Z` line (IAE already tabled); add `??1CThing@@MAE@XZ` 004c8310 witness
  00838740 (the old stand-in `?Destroy@CThingNoise@@QAEXXZ` was never tabled).
- Derived slot lines: slotderive gives 8 `add` lines for ??_7CThingNoise (`logs/slotderive.txt`), and slotscreen keeps all 8
  (`logs/SLOT_ok.tsv`). The coordinator applies those at landing.
  Slots 37-39 (0x004CD240 / 0x004CD260 / 0x004CD250) are bound for the first time. Two sources:
  - The CThing.h ORIGINAL_VTABLE declaration order, from the type records, puts SetThingStandingOn, then GetThingStandingOn non-const, then const.
  - The retail bodies match: 0x004CD240 is `ret 4` (one argument), and 0x004CD250 / 0x004CD260 are `xor eax,eax ; ret`.
  - FableWin.pdb's publics have the same donor order: 0x01CEE4E0 SetThingStandingOn, 0x01CEE4F0 GetThingStandingOn `UBEPBV1@XZ` (const),
    0x01CEE500 `UAEPAV1@XZ`. Retail likewise has const at 0x004CD250 before non-const at 0x004CD260, between DrawGetPhysicsDebugInfo
    0x004CD230 and GetFloorMaterial 0x004CD270.
  - FableWin is the only PDB set with these names (Ego_r has none), so they are one-PDB names.
- Tracker (trksim on HEAD 46ec71e054, with SELF_SYMBOLS, TABLE_CHANGES and the 8 kept slot lines): EXPECTED_MOVES.tsv lists 5 moves.
  0x00838560 / 0x00838740 go agree_unverified -> agree_pdb, and 0x004CD240 / 0x004CD250 / 0x004CD260 go None -> agree_pdb (slots 37-39). The
  multi-target count stays 22 -> 22.
- land_check pre: the claim copy stops only at `holds: no claim line starts with 'BEH23'`; the no-claim copy PASSes (`logs/REPORT_pre_noclaim.md`).

T3: closes no line by itself. It is part of nf310 line 1016 (the 0x00838740 binder now binds `??1CThing@@MAE@XZ`). nf437 does not close
(0x008385B0 is not ported). No nf374 line names any address here.

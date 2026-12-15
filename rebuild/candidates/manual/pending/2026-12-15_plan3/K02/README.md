# PLAN3 kit K02: 21 rtti_conflict deleting destructors become Option S thin rows of the units that emit them

Staged and gated; nothing landed. PLAN3 family A1 (rtti_conflict), the thin-row route the owner confirmed (EXTRA_RULES 2026-12-15, "rtti_conflict
and RTTI deleting destructors": an Option S thin row of the vptr-storing unit that already emits the destructor as a COMDAT equal to retail,
else the subclass in a shared header; never a row-local subclass). In-place rewrite of 21 landed rows (`OWNERS.tsv`); no new row.

## What each row was, and what it is now
Each row was a generated copy of a base class's deleting destructor (`??_GCIVCountedPointeeBase`, `??_GCAnimFilterBase`, `??_GCBankStateBlock`,
...) on a row-local class model, at an address that retail RTTI places in a subclass's vftable. Retail has no ICF (GOTCHAS 458), so the base
name there was wrong. Each row is now a thin row: comments, its full `// Leaf: ??_G<Class>@@UAEPAXI@Z`, its parent's `// Flags:` line when
the parent has catalog flags, and one `#include` of the parent unit's source. The row-local model is gone.

## Evidence, two sources per address
- **Retail RTTI.** `rebuild/manifest/rtti-vtables.tsv` places the address in a slot of the class's own vftable (slot and table in each row's
  header comment); `ghidra_out/labels_rtti_port_dtors.tsv` names the deleting destructor.
- **PDB.** The class name is in the PDB name sets (the tracker reads every new spelling agree_pdb).
- **The unit, measured.** `k02_screen` compiled every landed vptr-storing row of each class with its catalog flags and read the COMDAT
  defining `??_G<Class>@@UAEPAXI@Z`: size and bytes equal retail's at the address with relocation fields masked, and every relocation's
  symbol is bound in `reloc_bindings.tsv` at the address retail's own instruction reaches (the vftable store and `operator delete`).
  `logs/SCREEN.tsv` has every (address, unit) pair. The parent chosen is the lowest-address unit that emits the equal copy (retail's linker
  keeps the first definer in link order). The body is scalar (`test byte ptr [esp+4],1`), so the kind is `??_G`; two RTTI labels say `??_E`.

## Change per address (`OWNERS.tsv`, `OPTION_S.tsv`)
| address | was (old self) | now | parent unit (Option S) |
|---|---|---|---|
| 0x00429A45 | `??_GCAnimFilterBase@@UAEPAXI@Z` | `??_GCAnimFilterNoGroup@@UAEPAXI@Z` | 0x005B3E4E |
| 0x004A9260 | `??_GCNavigatorManagerExternalInterface@@UAEPAXI@Z` | `??_GCGameNavigatorManagerExternalInterface@@UAEPAXI@Z` | 0x004A6E30 (`/O2 /Oy /W3 /Gr`) |
| 0x004C3CD0 | `??_GC3DAnimationBlendState@@QAEPAXI@Z` | `??_GC3DAnimationBlendState@@UAEPAXI@Z` | 0x004BD6E0 |
| 0x005508B0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GC3DAnimationState@@UAEPAXI@Z` | 0x005502E0 (`/O2 /Oy /W3 /Os`) |
| 0x005DFEB0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentFlags@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFED0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentTransitionInTime@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFEF0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentDelayTime@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFF10 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentCombatHandedness@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFF30 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentCombatComboChain@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFF50 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentCombatRecoil@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFF70 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentCombatMisc@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFF90 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentCombatFlourishTargetOffset@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFFB0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentFollowingOnAnim@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFFD0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentSetCreatureMode@@UAEPAXI@Z` | 0x005DD670 |
| 0x005DFFF0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCAnimComponentFollowingOnAnimFilter@@UAEPAXI@Z` | 0x005DD670 |
| 0x0070FE30 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GC3DAnimationStateAlpha@@UAEPAXI@Z` | 0x0070D940 |
| 0x00A3A360 | `??_GCBankStateBlock@@UAEPAXI@Z` | `??_GCWADBankStateBlock@@UAEPAXI@Z` | 0x00A3A410 |
| 0x00A7D990 | `??_GCANavQuadTreeNode@@UAEPAXI@Z` | `??_GCNavBlockedQuadTreeNode@@UAEPAXI@Z` | 0x00A76900 |
| 0x00BB9960 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCEngineInternalPrimitiveParticleDecal@@UAEPAXI@Z` | 0x00BB8690 |
| 0x00BC2100 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCEngineInternalPrimitiveParticleSprite@@UAEPAXI@Z` | 0x00BC1420 |
| 0x00BC5320 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | `??_GCEngineInternalPrimitiveParticleLine@@UAEPAXI@Z` | 0x00BC4CD0 |

The rows and tests move to `<Class>_ScalarDeletingDestructor_<addr>` file names (FILES.tsv `add` + `delete`, CATALOG_EDITS Source /
TestSource; the tests keep their text). Two rows take their parent's CompilerFlags (0x004A9260 `/Gr`, 0x005508B0 `/Os`). Two oracle / manifest
names lose a stray underscore (`scalar_deleting_destructor` -> `scalar deleting destructor`, 0x004C3CD0, 0x00A7D990).

## Not in this kit (to K02b or later)
- **0x00A63320 CFontBankStateBlock.** Its unit 0x00A63630 emits `??_GCFontBankStateBlock` with retail's masked bytes, but the copy stores
  `??_7CFontBankStateBlock@@6B@` (0x0129DA5C) where retail stores CBankStateBlock's table 0x0129C82C (read from the bytes). The masked compare
  hides that; the relocation check does not. n13 counted Font among its three thin-row units; it is not one. Goes to K02b (header route).
- **0x00834CD0 CAnimFilterAnyGroup.** Its unit 0x00830DD0 emits the destructor with retail's bytes, but that unit's model of the
  CAnimFilterAnyGroup vftable puts the placeholder `?v02@CAnimFilterBase@@UAEXXZ` in slot 2, at this address (vtgate2), so the thin row would
  leave a second, wrong spelling there. To K02b with a note: the parent's model needs the real slot first.
- 0x005508B0 is in the kit: its parent 0x005502E0 changed in o03 (a6a9ebeede) and was re-screened and gated after it (still equal).
- **36 others of the 59 K02 candidates.** 20 have an emitting unit whose copy differs in length (30 v 31, or larger: the units are /O2 or /Os where retail's
  copy came from the other mode), 16 have no emitting unit. They are K02b's (subclass in a shared header) or need the unit's port first.

## Gates (`land_check.sh`: a byte copy of tools02's shared kit gate, since tools02 is not applied yet; last line `KIT_K02_All on origin/FullDecomp 81f3f9a4fa (tools02 applied at 6908de24e9; first passed at 818dea7b18), `logs/land_check.log`:
- header policy: 42 staged sources / tests, 0 gained warnings (the old rows' local models go; the thin rows define no class);
- catalog / oracle / manifest edits applied; table 21 adds, misses 0, multi-target 45 -> 45; residual-binder census 0 (RESIDUAL_OK: the four
  old base spellings remain the selves of other generated copies at their own addresses; the census shows no binder at these 21);
- **regrade 21 / 21 MATCH or RELOCATION_MATCH with PASS** (strict headers + strict leaf, catalog flags);
- pk_all: 0 gained NEQ. 22 copies the thin rows show are their parent units' own NEQ pick-any copies (the thin row *is* that unit), each
  `comdat_cmp` object-identical to the landed parent's copy (`PK_DEBT.tsv`, `logs/PK_DEBT_used.txt`) and booked as T3 debt (`T3_ADD.tsv`,
  8 lines: `_M_insert_overflow` of the AnimComponent vector, `~CEngineInternalPrimitiveParticleGroup` and its `??_G`, `HasTC`, `LowerBound`,
  `~CCountedPointer<CMeshDataBank>`, a `_Rb_tree::_M_erase`, and `??_GCAnimFilterBase` compared at 0x00834CD0);
- vtgate2: 16 objects read their parent unit's own verdict line for line (`VT_ACCEPT.tsv`, `logs/vt_<addr>.expected`, from the current
  vtgate2 on the parent's HEAD object); in every one the thin row's own slot reads OK, bytes EQ. 5 read GATE2 OK;
- 6b strong-definition pre-check: 0 clashes;
- 7d LEAFEQ 21 / 21: each parent's `??_G<Class>` equals the old row's `??_G<Base>` (size, bytes, relocations; map = the leaf pair);
- owner link (7b): 0 LNK2005 gained. The HEAD rows' objects showed 20 LNK2005 lines among themselves (the generated copies defined one
  base name strongly); the thin rows show none;
- tracker: moves 21 = EXPECTED_MOVES 21, no address gains a spelling; booking._PASS`)
All on origin/FullDecomp 81f3f9a4fa (tools02 applied at 6908de24e9; first passed at 818dea7b18), `logs/land_check.log`:
- header policy: 42 staged sources / tests, 0 gained warnings (the old rows' local models go; the thin rows define no class);
- catalog / oracle / manifest edits applied; table 21 adds, misses 0, multi-target 45 -> 45; residual-binder census 0 (RESIDUAL_OK: the four
  old base spellings remain the selves of other generated copies at their own addresses; the census shows no binder at these 21);
- **regrade 21 / 21 MATCH or RELOCATION_MATCH with PASS** (strict headers + strict leaf, catalog flags);
- pk_all: 0 gained NEQ. 22 copies the thin rows show are their parent units' own NEQ pick-any copies (the thin row *is* that unit), each
  `comdat_cmp` object-identical to the landed parent's copy (`PK_DEBT.tsv`, `logs/PK_DEBT_used.txt`) and booked as T3 debt (`T3_ADD.tsv`,
  8 lines: `_M_insert_overflow` of the AnimComponent vector, `~CEngineInternalPrimitiveParticleGroup` and its `??_G`, `HasTC`, `LowerBound`,
  `~CCountedPointer<CMeshDataBank>`, a `_Rb_tree::_M_erase`, and `??_GCAnimFilterBase` compared at 0x00834CD0);
- vtgate2: 16 objects read their parent unit's own verdict line for line (`VT_ACCEPT.tsv`, `logs/vt_<addr>.expected`, from the current
  vtgate2 on the parent's HEAD object); in every one the thin row's own slot reads OK, bytes EQ. 5 read GATE2 OK;
- 6b strong-definition pre-check: 0 clashes;
- 7d LEAFEQ 21 / 21: each parent's `??_G<Class>` equals the old row's `??_G<Base>` (size, bytes, relocations; map = the leaf pair);
- owner link (7b): 0 LNK2005 gained. The HEAD rows' objects showed 20 LNK2005 lines among themselves (the generated copies defined one
  base name strongly); the thin rows show none;
- tracker: moves 21 = EXPECTED_MOVES 21, no address gains a spelling; booking.

## Moves, tables, order
- `EXPECTED_MOVES.tsv`: the 21 addresses rtti_conflict -> agree_pdb (measured at 818dea7b18, after tools02's ??_7 change).
- `reloc_bindings.tsv`: 21 adds (`??_G<Class>` at each address, witness the parent unit, whose vftable binds it); no delete (no old self had a
  table line). `self_symbols.tsv`: 21 lines replaced. `T3_PORT_QUEUE.tsv`: 8 lines added.
- Crosses the 0x00840000 cut: 0x00A3A360, 0x00A7D990, 0x00BB9960, 0x00BC2100, 0x00BC5320 are at or above it (thin rows of their own units;
  no N2 sweep row is edited). Supersedes n13's 0x00A3A360 line (n13 stays held; its other five, Font included, go to K02b).
- `tools_used/`: the screen, build and stage scripts that made this kit (read-only on the tree; for the record, not run at landing). Independent of K03 / K07.

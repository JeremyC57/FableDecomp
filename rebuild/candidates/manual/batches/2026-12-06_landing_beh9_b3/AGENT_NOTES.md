# Agent BEH9 (2026-12-06): the behaviour lane after BEH8 (worktree wt_BEH9 = landing_beh8_b1 HEAD)

Tools: BEH8's `tools/` copied (paths -> agentBEH9 / wt_BEH9, oracle tag BEH9_, opt-in comments "agent BEH9"). New:
- **`tools/vtgate2.py <obj>...`** (ruling 9): every `??_7...@@6B@` COMDAT the object defines (row class AND bases, CIntelligentPointer too).
  Retail vftable found by RTTI (TypeDescriptor `.?AV<mangled>` -> COL sig 0 offset 0 -> the dword pointing at the COL + 4). Per slot: retail slot
  value must be a .text address; `??_G/??_E` -> our ??_G COMDAT bytes == retail (relocs masked), or an external ??_G that is bound; a bound retail
  address (reloc_bindings / self_symbols / landed `// Leaf:`; plus `VTG_EXTRA=<run SELF_SYMBOLS.tsv>` for BEST AFTER batches) -> the symbol must be
  one of them; an unbound address -> the symbol must be in a PDB name set (Ego_r / FableWin / egod_carved; NOTE). Retail longer than ours = BAD.
  A `??_7` not of the `@@6B@` form (multiple inheritance) prints BAD "check by hand". post.sh runs it after vtgate.py (VTGATE.txt).
  Reproduces ruling 9 on BEH8's Hover sources: slot 20 of ??_7CAIStateGroup_EnemyCreatureBase and ??_7CAIStateGroup_HoverMovementBase -> BAD.
- `tools/ppsub.sh '<header ERE incl \.h>' <out>`: landed sources including a matching engine header, clang -E -P with / without the overlay.

## b1 (item 1): the four Hover rows (BEH8 b3, held at landing by ruling 9) -- 4/4 RELOCATION_MATCH
- New add-only opt-in `FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_PURE_ISCOMBATSTATEGROUP` in CAIStateGroup_EnemyCreatureBase.h's `_VSLOTS`
  branch: `#ifdef M / protected: virtual bool IsCombatStateGroup() const = 0; / #else / <the existing line> / #endif`. Ego_r + FableWin type
  records (ctorq.py METH=IsCombatStateGroup): `protected pure intro virtual`. Retail 0x0128B8BC and 0x0128A1DC slot 20 = _purecall 0x00BFEA08.
  All four Hover classes override it (retail slot 20 = 0x00900C13 / 0x00900D03 / 0x00900C4D / 0x00900D3A; their headers declare it), so no C2259.
- Sources = BEH8 b3 sources + that #define + a "Ruling 9 (BEH9)" comment. Gates: vland strict RELOCATION_MATCH PASS x4, no WARN / RELOC_CONFLICT /
  RELOC_IDENTITY, RELOCSYM OK, PK 0 NEQ, vtgate OK, **GATE2 OK x4** (slot 20 now __purecall in both base vftables), PPCHECK ctor_decls=0 x4
  (009029ea alloc_decls=2 as in BEH8 b3: it includes HoverAttack.h too).
- hdrcheck2 (hdrcheck_latest.txt): CHANGED CAIStateGroup_EnemyCreatureBase.h default=same, all 11 macros =same. ppsub over every landed source
  including any engine/CAIStateGroup_*.h: files=895 differ=0 overlay_pp_errors=0 (b1/PPSUB.txt).
- Screen / holds by hand: no COORDINATION / T3_PORT_QUEUE line names the four addresses. lvw_b1 deleted.

## Item 2: respell run rs1 (runs/rs1, README there) -- 13 PRIORITY beh8 slot-method respells, objsec ALL_EQ x13
- access_fix.py (nf484) --wide --virtual --alias --ret on all 54 addresses: 14 candidates, all SKIP (base clause / pad models); so by hand with
  `tools/rsedit.py` (decl replace + Leaf + note) and `tools/rsone.sh <run> <a> <new>` (compile HEAD + new, objsec under self old->new; RENX=old=new
  for extra callee renames). `tools/vft.py <Class> [slot]` = retail vftable via RTTI; `tools/pdbq.sh <sym>` = which PDB sets carry it.
- Recipes: pad model without vptr -> the vptr takes the first 4 pad bytes; empty local base -> give it a never-called virtual (else `this`+4);
  engine/CAIStateGroupBase.h default branch flattens the vptr -> define FABLE_RETAIL_CAISTATEGROUPBASE (+_MEMBERS); bool return of a compare ->
  `if (x) return true; return false;` reproduces cmp/setle al.
- Holds at landing: T3 nf293 (0x0092B3E0) and nf305 / nf423 (0x0094C850) name two of the rows (release or hold).
- Not done: 0x009429C0 (bool return vs retail mov eax,1), the `_Methods` / `_Retail` / `TeleportMethods` alias rows (0x008FF9A0, 0x00934100,
  0x0091E480, 0x0095B280, 0x00970610, 0x00962B80, 0x00954B50, 0x008FD860: need the member declared on the real class, i.e. a header opt-in),
  the free-function stand-ins (0x00917110, 0x008FDB67, 0x009340F0, 0x009425E0, 0x00902134), InitStateGroup param-type respells (0x009174D0,
  0x0096C870), 0x00934920, the 3 UNRESOLVED `?M@S@@` lines, the 17 ??_G / ??1 lines, 0x0093D720, 0x008FE95B.

## b3 (BEST AFTER rs1): 5 inline Allocs -- 5/5 RELOCATION_MATCH strict
MazeRangedCombat 0x009026E7 (new add-only branch `FABLE_RETAIL_CAISTATEGROUP_MAZERANGEDCOMBAT_VIRTUAL_MODEL` in its header: the MazeTutorialBattle
VIRTUAL_MODEL form on MazeBase VIRTUAL_MODEL + PASS29; existing branches wrapped in its #else), ButterflyWander 0x00902318 / FireflyWander 0x008FF80E
(`tools/mkfly.py`: no-header class on FlyingThingBase.h, Ego_r members), MinionSitAtHome 0x009021F9 (SitAtWork 0x0090215C form + FrameToStopSitting),
PodiumEmoteNeutral 0x00902E3B (no-header on MinionBehaviourCrowdBase.h; the header declares the CG base ctor -> new `..._R1_IMPLICIT_CTOR` wrapper
via r1wrap.py). Gates: RELOCSYM OK, PK 0 NEQ, PPCHECK 5/5, GATE2 OK x5 with VTG_EXTRA=runs/rs1/SELF_SYMBOLS.tsv; against HEAD (vtgate.py, and
GATE2 without the extra) only the rs1 slots read BAD -> land b3 strictly after rs1. hdrcheck2: both headers default=same, every old macro =same,
the new macros DIFF; ppsub over their landed includers files=6 differ=0.
vtgate2 change: a ??_G/??_E slot whose COMDAT bytes differ from the retail slot is a NOTE (ruling 9 allows ??_G names; pk_all judges the copy) --
seen for CIntelligentPointer<CThing> / <const CThing> ??_G under /Os, identical to the landed MazeTutorialBattle 0x00902753 object's copy.

## Item 4
- 0x0052AD00 CThingMarker::Alloc (b2): ruling 5 test PASS (comdatcmp.py: all 36 non-leaf COMDATs identical to the landed 0x0083D460 Create object),
  ruling 9 gate BAD (wrong slot 2/3 spellings, short vftables) -> held, RULINGS_NEEDED.
- 0x00A36F70 named: `?CanAllocateClassInfo@CClassFactory@@QBE_N_N@Z` (Ego_r + FableWin; Ego_r.exe at $S/pdb/debug tlc/ego_r.exe: ??2CThing@@KIPAXI_N@Z
  0x004C9020 calls 0x00B76780 = that symbol, body mov al,1 / ret 4; CThingManager : CClassFactory). NAME_FIXES.tsv. CThing::Alloc 0x004CD4D0 not authored.

## Coordinator note (mid-run): CCreatureAction_ActivateZTarget / SheatheItemToInventory / HeroRangedWeaponUseDummy / CCombatAction_ControlledStrafeJump /
## UnsheatheItemFromInventory / UseObject headers belong to DEF7: none is in this overlay. HEAD moved to 64f2559611 (no BEH headers changed).

## Overlay (HEADERS/engine, 3 headers, all add-only; hdrcheck_latest.txt): CAIStateGroup_EnemyCreatureBase.h (_PURE_ISCOMBATSTATEGROUP, b1),
## CAIStateGroup_MazeRangedCombat.h (_VIRTUAL_MODEL, b3), CAIStateGroup_MinionBehaviourCrowdBase.h (_R1_IMPLICIT_CTOR, b3).
## Not reached: item 3 (JackOfBladesStage3), item 5, the remaining 41 PRIORITY beh8 lines (rs1 README lists them by kind), 0x0093D720, 0x008FE95B.

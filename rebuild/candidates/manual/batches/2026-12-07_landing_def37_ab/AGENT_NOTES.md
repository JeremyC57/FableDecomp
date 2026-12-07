# Agent DEF37 (2026-12-07): the def lane after DEF36 (worktree wt_DEF37)

## Status
| run | rows | state |
|---|---|---|
| runs/ab | 0x005F3BCF CTCInventoryAbilities ctor onto the shared headers (two add-only header opt-ins) | **READY pending R37-1 + R37-3** (strict headers + strict leaf RM PASS; pk_all 0 NEQ; vftables 86 + 4 slots, 10 slot targets with stand-in selves) |
| runs/ie | 0x0057832D CTCInventoryExperience ctor: UpgradableAbilities typed (retires `??0CAbilityComponentMap`) | **READY pending R37-2**, land after ab |
| runs/tm | 0x00525D90 onto stlport/fable_containers.h (R35-1 debt) + 0x004CD9D0 comment / Leaf | **READY pending R37-2** (0x004CD9D0 passes strict) |
| runs/hb | 0x004E7CC3 / 0x00606D20 secondary base onto NHeroInformationScreens::CBase (T3 nf303 entry 65) | **READY pending R37-1 / R37-2**, `--release-t3 nf303` |
| campaign runs 4-5 | 0x0047E07F; 0x0056BE00 / 0x00625ED0 | not attempted (context), HELD.tsv |

## Landing order
ab, ie (ie's delete relies on ab's add for the map spelling), then tm and hb (independent). hb with `--release-t3 nf303` (T3_PULL.tsv carries
the two exact lines). No HAND_TABLE_CHANGES (every table line is witnessed in its run). No relabel (no self or catalog name changes). No
DESCRIPTIVE_NAMES lines (every name used is a PDB or std:: spelling). No derived `??_E` lines. Moves: ab 3, ie 1 (measured after ab), tm 0, hb 3.

## Headers (only runs/ab changes headers; runs/ab/HEADERS + *.diff)
- engine/CTCInventoryAbilities.h: new `FABLE_RETAIL_CTCINVENTORYABILITIES_CTOR_VSLOTS` (the remaining overrides: OnCreate, OnInitialActivate,
  FrameUpdate, Copy, OnKill, GetClassTypeName, OpenInventory, OnItemSelected (FableWin only), ConstructScreen (#ifndef _SCREEN), GetScreenName).
- engine/NInventory_CTCInventoryBase.h: new `FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES` (ctor(CThing&), virtual ~, InitialActivate override),
  inside the non-COMPLETE branch, guarded against the two older blocks that declare the same members, access back to private after it.
- Neither is in BRIEF_BEH44.md's set (BEH's: CAIStateGroup*, NCreatureMode*, CTCCreatureModeManager*, NScript*/CScript*, CThing*, the named
  CCreatureAction_* / CCombatAction). hdrcheck2: default + every pre-existing macro =same (29 + 52); 542 landed includers preprocess the same.
- CWorld.h, stlport/fable_containers.h, stlport/fable_map.h untouched.

## Findings / recipe
- Template COMDATs (implicit instantiations) compile with the optimize-pragma state at the END of the TU, not at the include point: a trailing
  `#pragma optimize("", on)` after the leaf gives deferred pick-any copies /O2 (0x00512630, 0x0050FA40 EQ) while the leaf keeps /Os. A
  compiler-generated `??_G` takes the state of the function that first needs the vftable (the ctor): `optimize("y", off)` there gave `??_G` a
  frame (NEQ 0x005FA461); 0x005F3BCF does not need `y off` at all (VC7.1 keeps the frame for the argument-slot temporaries by itself).
- Explicit-specialization declarations (`template<> std::map<K,V>::map();`) keep a callee out of line without emitting its COMDAT; this
  replaced the HELD plan's MAP_CTOR_NOINLINE and avoided three NEQ /Os bodies. The fill value of `vector<long>(n, v)` homes in the dead
  argument slot only when the fill ctor body is visible (`_FILL_NOINLINE`); a declaration puts it at `[ebp-4]`.
- Member destructors are instantiated as "potentially invoked" by a ctor even with no EH; `FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY` keeps the
  map / tree / `_M_erase` copies (NEQ with a frame) out of the object.
- vtgate2 has no MI form. gen/vtmi.py = vtgate2.py plus one branch: an MI `??_7C@@6B<base>@@@` takes its retail address from its single
  reloc_bindings line. Control: byte-identical output to vtgate2 on the SI object of 0x0066E734 (runs/ab/evidence/VTMI_CONTROL_*).
- Base-table overload order: VC7.1 reverses an adjacent virtual overload group. Retail slot 80 is the `CThing&` AddItemToInventory
  (0x005BF654 `ret 14h`), 81 the index one (0x005BF32D `ret 18h`). `_VTABLE` (index declared first) emits them right; `_PASS22_DTOR` and
  `_ORIGINAL_COMPLETE_METHODS_PASS22` emit them swapped. The landed 0x0072DBE0 destructor's object has them swapped (FLAGS.tsv F37-1).
- Slot 76 0x004E7D4D: its self `GetEmptyItemText` is in no PDB name set; the header's `GetCategoryNameFromAssociation` placement (Quests
  override) stands (NAME_FIXES).
- 0x0057832D cannot take its full header port yet: four more map ctors and the list ctor have stand-in selves (HELD.tsv).

## Process disclosures
No git (the no-op shim only on PATH inside gen/trkrun.sh; land_check ran without it). Writes only under $A. No LANDING_IN_PROGRESS seen
during my grades. One background waiter (bg1) of mine used `pgrep -f` on its own pattern and then disappeared without finishing; I re-ran its
steps (strict-leaf grades, trackers) directly. No pkill; no process of another owner touched. Experiments in x/ (p1-p8, q1-q2, e1, c1, m1,
mg, ctl) are scratch; grade dirs deleted at hand-back.
- hdrcheck2 and the pk_all / vtmi / relsym calls ran without polling `$S/LANDING_IN_PROGRESS` (grades, compiles and land_check did poll; the
  flag was absent at those times except for the last probes, which waited). The ab relsym evidence shows 1 UNDEF: the vector<pair> fill
  spelling, which is 0x005F9BFE's self and is bound by the run's own add line.

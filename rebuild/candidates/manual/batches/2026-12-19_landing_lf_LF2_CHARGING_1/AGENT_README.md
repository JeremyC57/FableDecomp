# LF2_CHARGING_1: the scorpion king's charging event gets retail's inline destructors, so its deleting destructor lands and CEventBase's deleting destructor gets its PDB name

Link-first kit (LF2). It covers HOLDS.tsv item 0x0097C740 (pickany_differ) and the unresolved `??1CEventCreatureCharging@NEntityEvents@@UAE@XZ`
(d_function_no_table_from_deleting_dtor). 1 new row, 2 landed rows changed in place (one of them a respell), 1 shared header gets a guarded opt-in. Plain C++, no asm.

## Rows
| row | change | grade |
|---|---|---|
| 0x0097BDA0 CAIStateGroup_ScorpionKing::UpdateCombat | defines FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR before its includes; code unchanged | RELOCATION_MATCH, leaf unchanged |
| 0x0057A502 NEntityEvents::CEventBase `scalar deleting destructor' | respell + retype: `??_GCEventBase@@UAEPAXI@Z` on a row-local global `struct CEventBase` becomes `??_GCEventBase@NEntityEvents@@UAEPAXI@Z` on this header (FableWin + Ego_d ??_E / ??_7 spellings) | RELOCATION_MATCH, test PASS |
| 0x0097C740 NEntityEvents::CEventCreatureCharging `scalar deleting destructor' | new thin row (the NF422 ctor-owned pattern of 0x00811E70): includes 0x0097BDA0, the unit whose inline ctor stores the vptr and so emits the COMDAT | RELOCATION_MATCH, test PASS |

## Why
- Retail 0x0097C740 (31 bytes) is `test [esp+4],1; push esi; mov esi,ecx; mov [esi],0x0124F2C4; je; push esi; call operator delete; add esp,4; mov eax,esi; pop esi; ret 4`.
  0x0124F2C4 is the CEventBase vtable. It calls neither ~CEventCreatureCharging nor ~CEventBase, so retail had both inline and empty.
- The shared header declared both destructors out of line. The ??_G copy 0x0097BDA0 emitted therefore called an undefined `??1CEventCreatureCharging` (the unresolved link item) and did not match.
- With the opt-in, the copy is byte-identical to retail (relocations masked) and the undefined references to ??1CEventCreatureCharging / ??1CEventBase are gone.

## Header opt-in (engine/NEntityEvents_CEventCreatureCharging.h)
- `FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR` does two things.
  - It adds inline empty definitions of `~CEventBase()` and `~CEventCreatureCharging()` after the class. These are inline definitions of the destructors the class declares.
  - It wraps `class CEventBase { ... };` in `#pragma optimize("s", on)` ... `#pragma optimize("", on)`.
- **Fidelity: row device, not retail.** VC7.1 compiles a class's implicit deleting destructor under the optimise state at the class definition.
  - Retail's 0x0097BDA0 unit (speed) emitted a 31-byte speed ??_GCEventBase, which the linker dropped for the home 0x0057A502 (29 bytes, `pop ecx`, from a size-mode unit).
  - With the inline ~CEventBase our unit emits that copy too, and ??_7CEventBase in this unit reaches it, so the link-first gate needs it identical to the home. The region does that: comdat_cmp IDENTICAL to 0x0057A502.
  - It covers CEventBase only, so ??_GCEventCreatureCharging keeps retail's `add esp,4` form.
  - Coordinator ruling 2026-12-19. A trailing end-of-TU `optimize("s")` was tried first: it left the copy at 31 bytes and turned 4 other copies NEQ.
- No comment lines were merged or removed. The header's size assert is pinned with `FABLE_STATIC_ASSERT_AT(35, ...)` at its HEAD line. The other includers (0x0097C730, 0x0097C900, 0x008C4E20) preprocess to the same text (step 4b).
- The includer must take CEventBase from this header. Both 0x0097BDA0 and 0x0057A502 do. The region ends in `optimize("", on)`, so the size-mode 0x0057A502 restates its `optimize("s", on)` after the include.
- It also declares `GetType() const = 0` (retail vtable 0x0124F2C4 slot 1 is `_purecall` 0x00BFEA08, as NEntityEvents_CEventHitBase.h / _CEventKicked.h model it). vtgate2 found this once the CEventBase table was emitted.
- No layout change. Without the macro nothing changes.
- Because CEventBase is now abstract, 0x0057A502's `MakeOne` helper builds a CEventCreatureCharging. Its deleting destructor's inline CEventBase vptr store needs ??_7CEventBase, and so the leaf body.

## Names
- `??_GCEventCreatureCharging@NEntityEvents@@UAEPAXI@Z`: FableWin.pdb and Ego_d (egod_carved_names.tsv) give the slot's `??_E` spelling. VC7.1 emits the body as ??_G with ??_E a weak alias, so the leaf is ??_G, as in the landed 0x00811E70 / 0x00811E90.

## Link items cleared
- `??_GCEventBase@@UAEPAXI@Z` stand-in at the vtable's home 0x0057A502 becomes the PDB name. The stand-in `??_7CEventBase@@6B@` line for 0x0124F2C4 (witness 0x0057A502) is deleted, because the PDB-named line already binds that table.
- Not in this kit: the byte twins 0x0057F36F / 0x005C0754 keep the global stand-in spelling `??_GCEventBase@@UAEPAXI@Z`. Each is a separate size-mode copy in retail.
- HOLDS 0x0097C740 (pickany_differ).
- unresolved.tsv `??1CEventCreatureCharging@NEntityEvents@@UAE@XZ` (d_function_no_table_from_deleting_dtor).

## Notes
- The thin row lists three NEQ pick-any copies: `?Release` and `??1` of CDefPointer<CDefClassBase>, and GetTCDriver<CTCDPhysicalObstruction>.
  - They are 0x0097BDA0's own HEAD copies, unchanged in the owner and referenced by neither leaf.
  - PK_DEBT.tsv books them for 0x0097C740 with emitter 0x0097BDA0 (comdat_cmp against that object).
- Tracker moves (3):
  - 0x0097C740 - -> agree_pdb;
  - 0x0057A502 agree_std -> agree_pdb;
  - vtable 0x0124F2C4 split_fixable -> agree_pdb (its stand-in line is removed).

## Landing
- Queue subject: `land: LF2_CHARGING_1, the charging event's destructors become inline as in retail and its deleting destructor gets a row, 1 row + 1 in-place opt-in (link-first kit LF2_CHARGING_1)`
- Body: `Retail's deleting destructor 0x0097C740 of NEntityEvents::CEventCreatureCharging only restores the CEventBase vtable and frees, so both destructors were inline and empty, but the shared header declared them out of line, which left an unresolved ~CEventCreatureCharging and held the row. One guarded opt-in in NEntityEvents_CEventCreatureCharging.h, defined only by UpdateCombat 0x0097BDA0 (code unchanged), gives the inline forms; the deleting destructor lands as a thin row on that unit, RELOCATION_MATCH, test PASS.`

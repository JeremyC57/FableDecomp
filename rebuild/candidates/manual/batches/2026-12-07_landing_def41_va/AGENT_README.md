# runs/va (DEF41 scope 1b): vector<pair<long, CDefPointer<const CHeroAbilityDef> > > operator= 0x005FA1BA, _M_clear 0x005FA018, _M_allocate_and_copy 0x005F9A3C -- READY

| row | old self | new self | grade |
|---|---|---|---|
| 0x005FA1BA (177) | `??4?$vector@U?$pair@...@std@@@std@@QAEAAV01@ABV01@@Z` (one-argument vector, no allocator) | `??4?$vector@U?$pair@...@std@@V?$allocator@...@2@@std@@QAEAAV01@ABV01@@Z` (Ego_r + FableWin) | strict RM PASS |
| 0x005FA018 (35) | `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z` (shared made-up free function) | `?_M_clear@?$vector@U?$pair@...V?$allocator@...@std@@IAEXXZ` (STLport) | strict RM PASS |
| 0x005F9A3C (50) | `?_M_allocate_and_copy@?$vector@...@IAEPAU...@IPBU32@0@Z` (non-template member) | `??$_M_allocate_and_copy@PBU?$pair@...@?$vector@...@IAEPAU...@IPBU21@0@Z` (STLport member template) | strict RM PASS |

- 0x005FA1BA: the 0x005C1F42 recipe (runs/ia) over std::pair<long, CDefPointer<const CHeroAbilityDef> > (engine/CDefPointer.h, the landed ~vector
  0x005FA0E7 form). Retail callees 0x005F9A3C / 0x005FA018 / 0x005F8C63 (`__copy`) / 0x005F9A7D (`__destroy_aux`) / 0x005F9132.
- 0x005FA018: the landed 0x004EABC2 recipe; its `__destroy_aux` call binds 0x005F9A7D's landed self, so the last made-up binder of 0x005F9A7D
  (`?AutoTinyFinishRead_005f9a7d@@`) goes in the same run (the DEF40 NAME_FIXES pairing).
- 0x005F9A3C: added because the header's `_M_allocate_and_copy` is the STLport member template (`_STLP_MEMBER_TEMPLATES`; landed selves
  0x005C144A / 0x009F65E0 spell it `??$`); without it the operator= port would give 0x005F9A3C a second spelling. The landed 0x009F65E0 recipe.
- The old rows' `#pragma optimize("y", off)` is gone from 0x005FA1BA / 0x005F9A3C: size mode keeps retail's frames without it.
- No header change; full ports (strict headers pass on all three). Tests: unchanged standalone mirrors (0x005FA018 keeps its registered
  `AUTO_TINY_005fa018_TEST PASS`).
- **TABLE_CHANGES.tsv:** 3 deletes (the one-argument `_M_clear` and non-template `_M_allocate_and_copy` lines witnessed by 0x005FA1BA, and
  `?AutoTinyFinishRead_005f9a7d@@` witnessed by 0x005FA018; no other landed source emits them) and 2 adds (the new `_M_clear` /
  `_M_allocate_and_copy` selves, witness 005fa1ba). The `__copy` / `__destroy_aux` / `__uninitialized_copy` lines (witness 005fa1ba) stay.
  **relabel.tsv**: 0x005FA018 / 0x005F9A3C.
- Left (NAME_FIXES): 0x005F3DC6 still binds the made-up `??4CAbilityEntryVector@@` at 0x005FA1BA (R38-1 narrow-row debt).
- Gates: relsym 0 problems; pk_all no NEQ (0x005FA1BA 6 EQ, 0x005F9A3C 4 EQ); vtgate no vftables; ppcheck same x3.

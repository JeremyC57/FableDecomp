# runs/uLC2 (agent BEH45, 2026-12-07): CCombatSequenceBase ctor 0x008B0AB0 and PushAction 0x008B0B10 on engine/CCombatSequenceBase.h -- HELD (T3), graded READY

2 rows, ACCEPT 2/2 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered standalone tests PASS). Lands after uLC
(byte-identical CCombatSequenceBase.h; the ctor's emitted vtable binds its slots only with uLC's slot selves).

| address | change | grade |
|---|---|---|
| 0x008B0AB0 ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z | port: row-local class + hand-written STLport vector -> the shared header (NEW `_CTOR`: the public ctor declaration, Ego_r 0x008EC040 + FableWin), its `std::vector<CCombatAction>`, engine/CCombatAction.h. clear() -> erase -> __copy 0x008B25C0 + __destroy_aux 0x008B3010 through FABLE_RETAIL_STLP_COPY_NOINLINE / _DESTROY_AUX_NOINLINE_FASTCALL (tags homed in the dead `creature` slot). The row also defines the dtor (the retail TU's), so its pick-any ??_G is EQ 0x008B3430. Self unchanged | RELOCATION_MATCH PASS |
| 0x008B0B10 ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z | port: row-local class + hand-written vector + same-TU stand-in overflow -> the header (`_ACCESSORS`) and the shared push_back; FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY gives the retail leaf and drops HEAD's NEQ _M_insert_overflow copy. Comment: 80 bytes, not 78. Self unchanged | RELOCATION_MATCH PASS |

- No table change (every callee spelling already bound: __copy witness 0x008B0AB0, __destroy_aux witness 0x008B3430, _M_insert_overflow witness 0x008B0B10).
  No move (selves unchanged).
- pk_all NEQ=0 on both (HEAD: 0x008B0AB0 NEQ ReleaseData, 0x008B0B10 NEQ _M_insert_overflow; both gone). vtgate2 GATE2 OK for 0x008B0B10; the ctor's
  ??_7CCombatSequenceBase reads 19/19 OK with uLC's SELF_SYMBOLS as VTG_EXTRA (logs/vtgate2_extra.txt, object rebuilt with tools/clc.sh). Evidence: evidence/retail_<addr>.dis. hdrcheck2 `=same`, includer proof 221/221 SAME.
- **Held by land_check (T3):** 0x008B0AB0 is named by T3 nf293 (FAMILY UNIT, CCombatSequenceBase family ~60 rows) and 0x008B0B10 by nf303
  (census: its made-up AddAction binder lines, witnessed by 0x00906150 / 0x00906380 / 0x00908C80 / 0x009092C0 / 0x009093F0). This run retires
  neither line (it changes no binder). logs/land_check_pre_noclaim.log = the hold; logs/land_check_pre_noclaim_t3skip.log = PASS with
  T3PORT="008b0ab0:nf293 008b0b10:nf303", i.e. nothing else blocks. RULINGS_NEEDED: may these self-unchanged ports land ahead of their T3 units?

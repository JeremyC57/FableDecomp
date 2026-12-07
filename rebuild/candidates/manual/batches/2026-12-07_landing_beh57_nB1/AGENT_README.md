# BEH57 run nB1 (batch form, R56-2): 8 new tier-1 rows, the CGlobal_ / CExpression_ level-script Allocs (inline ctor, no-RTTI vftable)
| address | self (bound, witness 0x00CD52D0 RegisterScripts) | ctor (landed, same compiland) | ??_G (landed) | vftable (bound) |
|---|---|---|---|---|
| 0x00EE90A0 | ?Alloc@CGlobal_WatchForHeroDeathScript@NScript@@... | 0x00EE8E80 | 0x00EE90D0 | 0x012F5470 |
| 0x00EEA3E0 | ?Alloc@CExpression_FollowScript@NScript@@... | 0x00EE9F50 | 0x00EEA410 | 0x012F55B8 |
| 0x00EEA740 | ?Alloc@CExpression_WaitScript@NScript@@... | 0x00EEA430 | 0x00EEA770 | 0x012F55F8 |
| 0x00EEAE70 | ?Alloc@CExpression_DigScript@NScript@@... | 0x00EEA790 | 0x00EEAEA0 | 0x012F5628 |
| 0x00EEBD70 | ?Alloc@CExpression_PicklockScript@NScript@@... | 0x00EEB780 | 0x00EEBDA0 | 0x012F56D0 |
| 0x00EEC390 | ?Alloc@CExpression_StealScript@NScript@@... (engine/CExpression_StealScript.h, unchanged) | 0x00EEBDC0 | 0x00EEC3C0 | 0x012F5700 |
| 0x00EEC750 | ?Alloc@CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@... | 0x00EEC3E0 | 0x00EEC780 | 0x012F5730 |
| 0x00EECEA0 | ?Alloc@CGlobal_OpenChestScript@NScript@@... | 0x00EEC7A0 | 0x00EECED0 | 0x012F5760 |
Every self is in Ego_r + FableWin. Shape (all 8 identical): operator new(0x44), null check, CScriptBase::CScriptBase 0x00CB8110, Game +0x40, vftable.

## Form
- The row carries its owner, Option S (R48-1): the class's constructor is defined out of line in the row's TU, exactly as the landed ctor
  row and the landed ??_G row of the same compiland define it, and VC7.1 /O2 (/Ob2) inlines it into Alloc. (Retail: Alloc, ctor, ??_G,
  RegisterMain / Main / Init and the CSpawnedFunc slots of each class sit in one contiguous range, e.g. 0x00EE8E80..0x00EE90EF.)
- 7 classes have no header: declared in the row on engine/CScriptBase.h, as their landed ctor / slot / ??_G rows model them (CScriptBase +
  Game +0x40, sizeof 0x44), with RegisterMain / Main / Init declared (the landed slot rows' leaves) and no user dtor (implicit ??_G inlines
  ~CScriptBase as retail). 0x00EEC390 uses engine/CExpression_StealScript.h with no opt-in (BEH56's `_CTOR_INLINE` overlay is not needed).
- First form tried (in-class inline ctor; not kept): also RELOCATION_MATCH, but the inline ctor COMDAT is a pick-any copy against the
  ctor row's strong definition; same LNK2005 set, so the out-of-line Option S form was kept (it is the retail compiland's own form).

## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 8 / 8 (logs/vland_strict.log), no RELOC_IDENTITY / HEADER_POLICY.
- Relocation symbols (logs/relocs.txt): operator new 0x00BFEA1A, ??0CScriptBase@@QAE@XZ 0x00CB8110 (PDB, landed), the bound ??_7 of the
  class. No table change needed. objcheck9: bad 0 of 8.
- pk_all: plain run NOADDR 2 per row (new rows have no catalog length); with --row-length=46 --addrs (the ctor and ??_G rows' leaves) both
  copies EQ retail at their landed addresses (logs/pk_addrs.txt). symeq (logs/symeq.txt): the gained pick-any ??_G copy = the landed ??_G
  row's copy for all 8; the ctor copy = both landed definers' copies. The ctor
  rows' own ??_G copies differ from both (they declare an out-of-line virtual dtor: HEAD state, logs/symeq.txt).
- vtgate2: GATE2 BAD "retail vftable not found" x8 (no RTTI; logs/vtgate2.txt). vtnortti (R56-1, logs/vtnortti.txt): every slot OK in all
  8; 7 print RETAIL_LONGER at vt+0x14, which is the first slot of the next bound no-RTTI vftable ??_7?$CSpawnedFunc<class> (reloc_bindings
  lines in logs/vtnortti_R56-1.txt): not a failure by R56-1. DigScript's table ends on data (OK).
- Link (logs/LINK_R52.txt, VC7.1 link.exe pairs): each new object links clean with 0x00CDD2F0 / 0x00CDD310 and with the other 7 new
  objects; it fails LNK2005 only on its own class ctor against the ctor row and the ??_G row of the same compiland, which already fail each
  other the same way at HEAD (baseline lines in the same file). Option S (R48-1); RULINGS_NEEDED line 1 asks to confirm.
- Headers: none touched. Tracker (trksim2): no move. Witness stage (witsim, the rows + build_candidates entries + catalog lines simulated):
  8 / 8 RELOCATION_MATCH, 0 of 8 rows miss a pair, 0 table lines, control 0 NOT_REPRODUCED.
- land_check pre: not applicable to new rows (batch form, as nS1 / pP3).

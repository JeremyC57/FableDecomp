# T1B10 b2: 0x00E4E800 NScript::CV_BanditTollScript::CheckForBanditTollPaid (new, 3404 B)

- Grade (strict headers + strict leaf, `$A/t2/grade.sh`, oracle `T1B10_b2`): RELOCATION_MATCH PASS, test `00e4e800_TEST PASS`.
- Plain C++, existing per-TU opt-ins only (FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR, FABLE_RETAIL_CV_BANDITTOLLSCRIPT_TOLLBANDIT); no header
  change, no pragma, no flags. Identity: Ego_r.pdb 0x00E9FA10 + FableWin.pdb 0x03974D20.
- Shape: the main loop is `for (;;) { if (IsActiveThreadTerminating()) return; ... }` (the `break` spelling is also EQ), and it and the
  first bandit loop use the generated FOR form `if (false) {} else for`. With `while (!IsActiveThreadTerminating())` (or `for (; !IsAT; )`)
  VC7.1 tail-merges the pre-loop return's cleanup into the loop-exit set (3372 v 3404; retail keeps a full copy with its own epilogue and
  pads the loop top). Guard search (`break` spelling): none 5422, main loop only 4002, first bandit loop only 5360, both bandit loops 4783,
  all three EQ; main + first bandit loop (the row) EQ.
- Hit test: `MsgIsHitBy(H) || (MsgIsHitByAnySpecialAbilityFrom(H) && !MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, H))`
  (engine/EHeroAbility.h); CPredicate_And built by `operator&&` (right operand evaluated first, as retail).
- Inline CScriptThing ctor/dtor and Msg* wrappers per TU, as the landed 0x00E6AF20 / 0x00EBF390 rows; vector<CScriptThing>::~vector is the
  default inline body (declaring it out of line, as CTollBandit::Main does, is wrong here: retail expands it at the exits;
  FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE gives 4618-6139 B).
- Pick-any: pk_all 10 EQ / 0 NEQ / 26 NOADDR (template helpers with no retail address), pickany_vs_retail 9 EQ / 0 NEQ (logs/PKPROOF.txt).
  relsym: 0 problems (logs/RELSYM.txt). ppcheck same (logs/PPCHECK.txt).

## Names
No NAME_FIXES. The leaf is the PDB spelling; reloc_bindings already binds it (`?CheckForBanditTollPaid@CV_BanditTollScript@NScript@@QAEXXZ
00e4e800`, caller 0x00E4B5B0). Callees are bound at HEAD (vland reported no RELOC_NAME warning).

## reloc_bindings
TABLE_CHANGES.tsv is header only. Added / deleted / respelt by this batch: none; vland.log shows no RELOC_NAME warning, so every callee is already bound.

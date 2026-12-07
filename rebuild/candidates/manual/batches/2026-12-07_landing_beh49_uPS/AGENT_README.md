# runs/uPS (agent BEH49, 2026-12-07): the CastPhysicalShieldSpell ctor 0x008BB6F0 to its PDB reference form -- READY (independent)

1 row, ACCEPT 1/1 strict headers + strict leaf (RELOCATION_MATCH + test PASS).

| address | was | now | name source |
|---|---|---|---|
| 0x008BB6F0 | ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@PAVCThingCreatureBase@@J_NABVCCharString@@JM@Z (pointer form; row-local class, hand-split `== ""` with goto) | ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@AAVCThingCreatureBase@@J_NABVCCharString@@JM@Z | Ego_r 0x008F3C30 + FableWin 0x02A188D0 |

- Body: `if (animationName == "") { OneAnimCast = false; CCharString name("ST_RELEASE_PHYSICAL_SHIELD"); SetCombatAnimation(name); } else { OneAnimCast = true;
  SetCombatAnimation(animationName); }` on the shared fable_string.h CCharString::operator==(const char*) (null arm: strcmp intrinsic `repz cmpsb`; else
  the out-of-line 0x004115A0). The named local is needed (a bare temporary reuses eax: the only DIFF of the first trial).
- Header engine/CCreatureAction_CastPhysicalShieldSpell.h (add-only): new `_OVERRIDES` (FinishAction slot 4, Clone slot 11; Ego_r + FableWin) in the
  `FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD` class, which with its Initialise, NF74 `_CTOR` and `_RTTI_DECLS` PerformAction is the full override list,
  so the row emits the full vftable 0x0127BDCC. hdrcheck2 every macro `=same`; includer proof 8/8 SAME.
- vtgate2 GATE2 OK (slot 0 ??_G 0x008BDDC0 is still a made-up self and passes on bytes: a lead, NAME_FIXES). pk_all NEQ=0. Relocation symbols: bound callees, ??_7.
- Callers: five call sites (0x008C29F0, 0x008E0060, 0x009092C0, 0x009093F0, 0x0091F0D0); every caller row already declares the ctor through the shared header's
  `_CTOR` (the reference form; evidence/callers_scan.tsv). No table line changes. land_check pre (no-claim) PASS (no T3 line).
- EXPECTED_MOVES: 0x008BB6F0 split_fixable -> agree_pdb.

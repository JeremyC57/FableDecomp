# runs/fc (DEF21): three empty CComponent virtuals respelt onto engine/NUISystem_CComponent.h (DEF20 NAME_FIXES + slot-conflict follow-ups)

| row | old self (row-local stand-in) | new self (Ego_r + FableWin) | slot | grade |
|---|---|---|---|---|
| 0x0052F140 (`ret 4`) | `?RemoveChild@CComponent@@QAEXH@Z` | `?FakeChildDying@CComponent@NUISystem@@UAEXPAV12@@Z` | 89 | MATCH strict |
| 0x0052E710 (`ret 4`) | `?ChangeState@CComponent@@QAEXH@Z` | `?ChangeState@CComponent@NUISystem@@UAEXK@Z` | 48 | MATCH strict |
| 0x0052E840 (`ret`) | `?ProcessChangeState@CComponent@@QAEXXZ` | `?ProcessChangeState@CComponent@NUISystem@@UAEXXZ` | 58 | MATCH strict |

Folding check (rtti-vtables-full.tsv; these are tiny bodies): every reference to 0x0052F140 is slot 89 (col_offset 0) of one of the 41
CComponent-derived vftables; 0x0052E710 / 0x0052E840 are referenced only by CComponent's own vftable 0x0124608C (slots 48 / 58); no
call site. Header: the shared NUISystem_CComponent.h as landed (no change; declarations at slots 48 / 58 / 89). relabel.tsv renames
0x0052F140's catalog RemoveChild -> FakeChildDying (the other two keep their names). pk 0 NEQ, relsym 0, no vtable emitted (the
three objects define only the member). Tests: host models printing HEAD's registered PassPatterns (PASS_0052f140 / _0052e710 / _0052e840).
No TABLE_CHANGES (no binder targets these addresses). Independent of me1 / me2 / cc; with cc it clears the slot-48/58/89 CONFLICTs of
the hand-read ??_7CComponent (cc evidence/mivt_dtor_after_owners.txt). land_check pre: only the claim line; rest PASS, stale 0.
EXPECTED_MOVES: the three rows agree_unverified -> agree_pdb (measured alone and after me1 + me2 + cc: the same three moves).

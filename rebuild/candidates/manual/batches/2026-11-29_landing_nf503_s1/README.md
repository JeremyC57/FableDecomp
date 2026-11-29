# NF503 s1 landing (2026-11-29): the scope route over the generator-ready rows, 20 rows

The hand-back is in `pending/2026-11-29_nf503_handback/`. R502-1 ran the 40 generator-ready scope rows as one batch. 6 wait on
CParticleEmitter.h (R503-5, now HP9's last item), and of the other 34, 20 are accepted (59%).

## Landed (land_scripted, 20 rows, 0 held at landing)
- Each row's local class model moves into the namespace or outer class its PDB spelling names. The choice is recorded in the row
  (R502-3); 0x00D38000 / 0x00D387A0 nest in NScript::CQ_FireHeartScript.
- **Catalog:** 19 Module relabels to the PDB scope (RHP6-7). 0x00B102C0 already had its scope.

## Gates
**NF503's:** vland HEAD = new; objgate ALL_EQ with `.drectve` equal; name_gate and NEWSYMS (R499-3b); pk; link; definer sets with a
planted control; the callee check, differential.

**The coordinator's:**
- rows.txt = ACCEPT; `orig/` = HEAD.
- vland `--recheck-landed`: 20 / 20.
- **defcheck, absolute:** every call bound at an agree_pdb address equals that address's self, 20 of 20, none bad.
- **R502-2 / R503-7:** 0x00D151D0, 0x00DD5860 and 0x00E27AC0 carry NEQ copies of `CScriptThing::IsAlive` (0x004AB130). The pvr files
  read "not referenced by the leaf" (a virtual reached through the vftable), so they are booked as RHP6-4 debt. 0x00B21C90's
  leaf-referenced copy keeps it held.
- **Debt:** 19 rows are HEADER_POLICY on both sides (strict_header_policy, R502-2) and 3 carry the RHP6-4 lines above, all in
  DEBT_BY_CLASS.tsv.
- **Tracker** against the pre-landing status, with the catalog applied: exactly the 20 split_fixable -> agree_pdb, nothing else.

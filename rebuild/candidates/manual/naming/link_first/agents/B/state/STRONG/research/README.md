# Research answers for STRONG_LIST (agents SR1 to SR12, 2026-12-22)
- One folder per finished agent: PROPOSALS.tsv (name and evidence per row), ROUTES.tsv (fixing route per caller, tried or not), NAME_FIXES.tsv (landed names shown wrong), recipes/ (sources that match, headers.patch).
- Grades are trial compiles (RELOCATION_MATCH in a private tree), not gate results. The coordinator's rulings are already in the tables.
- Rulings: 00592dfb, 00593800 and 0059382b hold CContextSensitiveItemDef (twin 005f8578 stays CHeroAbilityDef). 0057a3a2 becomes pick-any by rule 3. 0067cb20 / 0067cc50 may keep the ??4CDefClassBase copy that landed 0067c520
  already emits. 008fadb0 may take /d2inlT400 with an Inline-budget line, as landed 008fac30. 00c5c130 is a TU-local static: Option S, owner 00c5ca60 (account A).
- SR2: 25 rows proven, 29 of 29 routes tried and matching, every home port IDENTICAL to its callers' copies (AGREE.tsv). Its homes use explicit instantiations of the shared STLport templates, which stay outside rule 3 (owner, 2026-12-19).

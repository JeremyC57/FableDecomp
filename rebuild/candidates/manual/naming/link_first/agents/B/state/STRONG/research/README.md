# Research answers for STRONG_LIST (agents SR1 to SR12, 2026-12-22)
- One folder per finished agent: PROPOSALS.tsv (name and evidence per row), ROUTES.tsv (fixing route per caller, tried or not), NAME_FIXES.tsv (landed names shown wrong), recipes/ (sources that match, headers.patch).
- Grades are trial compiles (RELOCATION_MATCH in a private tree), not gate results. The coordinator's rulings are already in the tables.
- Rulings: 00592dfb, 00593800 and 0059382b hold CContextSensitiveItemDef (twin 005f8578 stays CHeroAbilityDef). 0057a3a2 becomes pick-any by rule 3. 0067cb20 / 0067cc50 may keep the ??4CDefClassBase copy that landed 0067c520
  already emits. 008fadb0 may take /d2inlT400 with an Inline-budget line, as landed 008fac30. 00c5c130 is a TU-local static: Option S, owner 00c5ca60 (account A).
- SR2: 25 rows proven, 29 of 29 routes tried and matching, every home port IDENTICAL to its callers' copies (AGREE.tsv). Its homes use explicit instantiations of the shared STLport templates, which stay outside rule 3 (owner, 2026-12-19).
- SR4: 37 rows proven, 40 of 42 caller lines tried and matching; the other two (00436ac0, 00440990) have a right self and need only binder respells (6 and 20 callers).
- SR3: 24 rows named, 27 of 31 caller lines tried and matching; the four lines of caller 0052c300 depend on re-porting 0052bca0 first. Its std spellings say DESCRIPTIVE where the other folders say PROVEN / std: same evidence, treat them alike (account A's NR folders use PROVEN / std).
- SR8: 26 rows proven, 54 of 56 caller lines tried and matching; HOMEEQ.txt has the home v caller comparisons (17 of 17 IDENTICAL), KITS.tsv the edited rows per kit group.
- HIDDEN.tsv / hidden_binders.py: landed rows that use a wrong spelling of a STRONG_LIST home outside their graded function (not in the binder index). Read from the object symbol cache; interim while research runs.
- SR11: 28 rows named (26 proven, 2 descriptive), 37 of 39 caller lines tried and matching; open: 0056be00 (accepted by main, landed precedent) and 00502170.
- RIGHT_COPIES.tsv / right_copies.py: landed objects that define a copy of a STRONG_LIST home under its right name (mostly ordinary pick-any copies; compare per kit).
- SR10: 28 rows proven, 82 of 94 caller lines tried and matching (the lane also covers 67 callers outside the list). 006e93c0 is solved by SR11's recipe.
- SR5: 34 rows proven, 37 of 44 caller lines tried and matching; in the other seven the function matches but an extra copy differs.
- SR6: 34 rows named (28 proven, 6 descriptive), 42 of 47 caller lines tried and matching; open: 008a89d0, 0092e950.
- SR7: 30 rows: 27 named and proven, 3 open (004b96f0 name swap, 009d2a40 right as it is once 00567560 is respelt, 00c37bd0 no name found); 47 of 48 caller lines tried and matching.
- SR9: 25 rows proven, all 56 caller lines tried and matching.

# UNIT_00c3b0b0

## Name
- 00c3b0b0 SSampleIndexNode::GetKey() const: DESCRIPTIVE (libpk has no PDB, RTTI or string for it). Basis: the struct and the class CSampleIndexMap are declared in libpk/CBankProcessor.h and used by landed rows 00c3b0c0, 00c3b0e0 and 00c3b440; the caller 00c3b540 already calls it GetKey() const. Landed self ?M@C00c3b0b0@@... is a placeholder, its label NCreatureMode::CModeBlock::GetAnimFilter is propagated.

## Rows to edit: one Option S unit, owner 00c3b0b0 (symbols: rows.tsv)
- 00c3b0b0: SR6 recipes/homes/00c3b0b0.cpp: GetKey and the four comparators. It stays strong.
- 00c3b4d0, 00c3b500, 00c3b520: thin rows, drafts/. New selves CSampleIndexMap::IsEqual / IsLess / IsKeyEqual, the names the landed header declares (old: CSampleIndexComparator).
- 00c3b540 (claim it): thin row, draft in drafts/. New self CSampleIndexMap::IsKeyLess (old: the CUnprovenKeyedList_00c3b540 template).

## Settled: do not decide again
- 22 landed getters share this body. This one is told apart by its callers 00c3b4d0 00c3b500 00c3b520 00c3b540; 00c3ab20 is SDriverIndexNode's (sheet UNIT_00c3ab20, same form).
- descriptive_names.tsv: add 00c3b0b0 and 00c3b540, replace the spelling of the three others; basis `one-source:libpk/CBankProcessor.h`, note "libpk descriptive name (vendor rule)". tables.tsv has the present lines.
- Parents first: the owner's strong copies are those of its own thin rows only.
- The two rows of labels_codex_plan5_CX_D8_PKCTRComparators_1 keep the old names; label files are left alone.

## Read or inferred
- Read: recipe objects (every function equals retail), header, descriptive_names, label notes. Inferred: nothing beyond the names, which are descriptive.

STATUS: READY

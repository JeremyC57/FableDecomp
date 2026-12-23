# C5: engine class tables, round 2 (211 input tables, 492 slot entries). Row base 4ff669056a; claims read at origin/FullDecomp c3c87bce00 (13:13)

| | auto | hand | open | for others |
|---|---|---|---|---|
| tables | 124 (113 my text, 11 A's RS3 text) | 46 (7 with a right text that breaks the header rule) | 0 | 41 (24 CHUNK, 6 PMAN headers, 11 earlier) |
| slot entries | 248 | 45 | 0 | 199 |

All auto rows are compiled: function bytes kept, table right slot by slot against Fable.exe. 21 of the 124 stand in a row that also emits a ??_G / ??_1 copy that is not retail's (`COPY DIFFERS` in EDITS.tsv): not finished by themselves.

**Order:** GROUPS.tsv. `blocks/` first (switches off by default), then `rows/` (full texts, authoritative; do_row.py reproduces them except for the 22 shader rows and three finished by hand), then the renames.
**Files:** EDITS, GROUPS, OPEN (empty), FOR_OTHERS, SOURCE (row: ours or A), VT_ACCEPT_LINES, DESCRIPTIVE_NAMES (5 lines), rows/, rows/local_bases/ (right, but with class models in the row: `hand`), blocks/, tools/.

**Against A's RS3:** 130 rows proven by both were compiled side by side. In 13 rows A's text leaves the table of my list incomplete (SOURCE.tsv names 11; 00b52250 00b8d780 are held by B); CShaderDataBank slots 6 / 19 differ in 3 more (00a62020 00a620d0 00a62860): retail has 0x009CE5E0 / 0x009CBD10, the functions of CBankFile's own table; A declares overrides.
A was right on slot 1 of CPixelShader / CVertexShader (CShaderBase::GetDebugName 0x00987CF0): taken over, new switch FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE.

**Includers, switches off:** 5,638 units preprocessed, all equal; 729 more for the two shader headers, all equal. 40 random rows compiled both ways: objects equal.
**CEngineInternalPrimitiveBase.h:** 139 rows see the wrong order of SetChildPrimitive (not about 36). Only 00b9c6f0 and 00ba0fc0 need the switch (their objects hold the tables); both proven with it. The other 137 emit no such table; the 7 that name the function keep their bytes either way.
**vtgate2, 47 IPRIM / COMP rows:** 15 OK, 20 OK once the renames are in, 8 with a wrong ??_G copy (members with destructors are missing in the row's base models), 1 wrong at HEAD too (00b3eca0), 3 other (00b2f5d0 short shader tables; 00b8b630 00b8c790 ambiguous RTTI name). PMAN too: 16 of 23.

**Corrections of round 1:** four proposed ??_G renames were wrong (0x00B2F5D0 0x00B3AAD0 0x00B83D20 0x00B8C790 are adjustor thunks with the right name already); two more had the wrong form. LHA::CFileManager, CFile and CAllocator do have method names in both PDBs (CreateFileObject; GetLength, BlockRead, GetBlockSize, DeleteMe; Malloc, Free).

**Fault tests:** renames.py 24 of 24; plan_rows.py 8 of 10 (the other two classes have a base with virtual functions, there `script` is right); assemble.py 4 of 4; includers.py 22 of 22 units; compare_a.py and sample40.py noticed theirs.

**Not checked:** verify_and_land.py, behaviour tests, the link gates (6b), vtgate2 outside IPRIM / COMP / PMAN, the hand lines, callers of renamed rows, the census.

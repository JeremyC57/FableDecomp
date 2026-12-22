# GEN_PK1: 85 libpk list comparators take generated link-only names

85 rows, 85 tracker moves to generated_linkonly. Proposal: NR1, 2026-12-21, approved by main.

**Problem.** All 85 rows shared the stand-in `_Compare@8` (`extern "C" ... __stdcall Compare`). One spelling for 85 addresses cannot link.

**No name evidence.** The rows are slots 0 to 3 of the libpk list vftables. libpk has no PDB and no RTTI, and NR1 found no name in the PDB
name sets, the retail strings or the GameCODA 2.10 SDK. Some of the tables have a landed class name; those names are descriptive, so they are
not name evidence for these rows.

**Names.** `PKCTRList_<slot>_<address>`, one name per address:

| stem | slot | body |
|---|---|---|
| PKCTRList_IsEqual | 0 | a == b |
| PKCTRList_IsLess | 1 | a < b |
| PKCTRList_IsKeyEqual | 2 | key equals item key |
| PKCTRList_IsKeyLess | 3 | key below item key |

The slot order comes from the pure base table 0x012B1AB0 (`rebuild/include/libpk/PKCTRList.h`). DESCRIPTIVE.tsv gives each row's tables, basis
`generated:link-only`. A later name replaces the generated one.

**Edit.** The `extern "C"` name becomes a C++ name; the body and the types stay. objeq_rename passes on the whole object of each row.

**Old spelling.** `_Compare@8` ends with no definer and no binder: every definer is in this kit, and no landed row binds it.

**Left out.** 0x00C3A700, 0x00C3A720, 0x00C3A740, 0x00C3A760 and 0x00C3A780 are constructors of landed libpk classes; they get those names in a
separate kit.

## Landing
- Queue subject: `land: 85 libpk list comparators leave the shared _Compare@8 for generated link-only names (PKCTRList_<slot>_<addr>), 85 rows, 85 tracker moves to generated_linkonly (GEN kit GEN_PK1)`
- Body: `The rows are slots 0 to 3 of the libpk list vftables; libpk has no PDB or RTTI, and NR1 found no name in the PDB sets, retail strings or the GameCODA SDK. The stem is the slot's role in the pure base table 0x012B1AB0. Identifier-only edits, objeq_rename 85 / 85; descriptive_names basis generated:link-only. _Compare@8 ends with no definer and no binder.`

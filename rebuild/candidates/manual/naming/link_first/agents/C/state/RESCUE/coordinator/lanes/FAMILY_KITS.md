# Kits by family (owner, 2026-12-27)

Owner: "For the remaining tables, you can go back to normal kits with the tables mixed in if they are related to the family the kit is part of".

1. A kit is one family again: names, wrong calls, headers, missing homes AND the open class tables of the same classes or headers. It need not correct a table any more.
2. Before a kit is drafted: look in $S/lanes/CB1/OPEN_TABLES_NO_DRAFT.tsv (383 tables without a draft on 27 Dec) and in $S/research/NAMES_LATER.txt for rows of the same classes, bases and headers. What belongs to the family goes in, so that no header or row is opened twice.
3. Unrelated rows are not put in only to fill a kit. Tables with no name work around them stay table kits.
4. Kits that are built, in a gate or about to be built stay as they are: C_BANK_CLASS_1/_2, C_CODACTOR_1, C_STREAMCTOR_1, C_OTHTAB_1.
5. Everything else stays: claims first, my reading before the gate, one gate per builder, no new kind of exception, two builders.

Families to start from (rows and drafts; check at HEAD):
| Family | Name work waiting | Open tables that belong to it |
|---|---|---|
| shot definitions | six homes in RENAMES.tsv | 14 tables, C_SHOTTAB_1 (CB1) |
| hero stats and combat abilities | 0x00453687 0x004536A4 0045368c 00453698 00458aa7 00458c19 00461f7c, engine/CHeroCombatDef.h; hero stat classes header | 01232484 01232498 01232E04 01232E6C 01232ED4 01232F3C 01232FA4 01234CF4 01234D5C 01234DC4 01235274 |
| inventory screens | E4_INVSTAT_1 (22 rows), name of 0x005BE119 | 0125301C 01253034 01253DBC 0123A3E0 01253FE0 01253FF4 |
| opinions | C_OPINIONVEC_1 | 012361DC 01233FF4 0125EA44 |
| CTC lists and owners | C_CTCLIST_1, 0x004B8920, 004e2763 004e3ee1 0075fc40 004db72d 004e4082 0057988c | 012411FC 012412A4 01241AB4 |
| particle components, surface cache | C_PRIMHOMES_1 where it touches them | 012A04AC 012A0624 012A0934 012A0B14 012A116C, 0129F348..0129FB84 |
| creature AI groups | rows of the same groups in C_SIG_*, C_APPRENTICE_1 | C_AISTATE_1/_2/_3/_5 (CB2) and the lines 008f..-009.. of the list |
| statics and GUI definitions | E4_STATICS_2 (35), E4_GUIDEF_1 (14) | none found yet |

Hints from A (27 Dec 01:13 UTC): twelve partial old drafts, not compiled, prove nothing: agents/A/for_c/TABLE_DRAFTS: 004304a0 00458c19 0047df8a 004de8c2 004e26f1 00693c70 006ddae0 007a66a0 007e14c0 008ec850 0090151a 0094d020. A's condition: a table that a kit touches has to be right or stand in VT_ACCEPT.

# Class tables of all landed rows compared with Fable.exe (third full run, 2026-12-28)

Base efd2b21183 (12,456 files, thin rows left out: their object is that of the row they include). The 272 rows that later landings touch, those with a fault and the four files without a result were compiled again at 03632d4808.

| | 25 December | 28 December |
|---|---|---|
| Tables compared | 4,601 | 4,406 |
| Without a fault | 2,601 | 4,397 |
| Wrong or short in some object | 2,000 | 9 |

The totals are not the same set: the first two runs counted a table once for each name it had. By address, 1,803 tables were faulty on 25 December; of those 1,795 are right now and 8 are still faulty. One is new in the list, 0x01264214: it was not compared before.

**State 28 December, 20:05 UTC: all nine have landed and were read again in the kits (every slot right):** five with C_PREDICATE_1 (8a2bbcb87f), 0x01238C8C in two rows with C_LASTTABLES_1 (2b317fbee3), 0x0124A970, 0x0124A994 and 0x01264214 with C_LASTTABLES_2 (1af830e8bd). The list below is the state of the sweep.

**The nine that are left** (`ALL_FAULTY.tsv`):

- Five predicate tables, 0x012C32F0, 0x012E1B70, 0x012F6628, 0x012F6780, 0x012F678C: the short copies of 0x00EF6F40, 0x00EF6FE0, 0x00EF7060. Kit C_PREDICATE_1 has them.
- 0x0124A970 and 0x0124A994, `CRedefinerList`: rows 0x00557340 and 0x00557350 (five slots lead to the base class's function); 0x00556350 and 0x00557360 hold them right.
- 0x01264214, `CCreatureAction_SummonerFlameSlice`: row 0x006F89F0 has a local class with one slot of 81; 0x006F5B50, 0x006F5C10 and 0x008CBCA0 hold it right.
- 0x01238C8C, bound to the local class `CScriptThingInline`: rows 0x00D907B0 and 0x00D90B30, one slot of 79.

**Names** (`NAMES.tsv`, 554 lines, 458 rows): the slot leads to the right function, but our object calls it by a name that no landed row has. A link without our tools would miss it. 549 of the functions are landed under the name in the column `landed_name`.

**Not compared:** the 38 names of `NO_ADDRESS.tsv` have no known address in Fable.exe (local stand-ins, a few abstract bases), and the names of `SHARED_NAMES.tsv` stand for several tables.

**Tables in an unnamed namespace:** `tabsweep.py` cannot look them up, their name holds a hash that differs from file to file. `tabsweep_anon.py` compares them without the hash: 44 tables, all right. Among them are 15 Kraken tables that had a plain name on 25 December.

**Coverage:** no object among 55,305 stored ones (23 December) defines a class table and stands outside the list. Four files needed a hand: 0x00C28DC0, 0x00C28E50, 0x00C298D0 (VS 2003 headers) and 0x0076A990 (path too long); all right.

Files as in `../table_sweep_2026-12-24/README.md`. Order of the tools: `tabsweep.py`, `tabsweep_anon.py`, then `tabfinal.py`, `tablen.py`, `taball.py`; they need the retail exe.

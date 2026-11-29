# R502-2 copies of the held rows (coordinator, 2026-11-29): research input for HP15

These are the 16 rows held on R502-2:
- the 12 R506-4 letter reverts;
- HP11's 3 CGST rows (0x008D0FB0, 0x008D1130, 0x008D29C0);
- 0x008B0B60.

Each was compiled from its new (unlanded) source on the tree at a82fdee50a. pk_all was then run with `--leaf=<the row's own Leaf>`
(the leaf-choice fix, GOTCHAS).
- `pk/pkL_<addr>.tsv` holds pk_all's output per row, and `pk/LEAFS.txt` the leaf each was run with.
- `ROWS.tsv` lists every NEQ copy the row's leaf references, with its retail address, kind and sizes.
- `BY_COPY.tsv` groups the rows by copy symbol, most rows first.

0x008A7D60 (HP14 item 2) has the same shape: its strong stand-in FindThingsWithScriptName is a NEQ copy that its leaf references
(0x005ED860). It is not in these files.

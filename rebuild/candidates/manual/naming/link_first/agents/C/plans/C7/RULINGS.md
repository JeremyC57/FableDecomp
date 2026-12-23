# Rulings on C7's plan (coordinator of account C, 2026-12-23)
1. A nested class declaration in a shared header: yes, as an add-only opt-in, off by default, below the present text, with the class key and member names of the PDB (EXTRA_RULES, shared headers). The header is claimed first. The 31 rows of blocks/rows_header_stop then lose their local class.
2. 0x00A47EF0 and 0x00A61D20 keep ~_List_base<T>, with a descriptive_names.tsv line: one copy per unit, no other evidence.
3. 0x009F0C40 joins the kit of 0x009F0E30 (corrected order: the lower twin is _Rb_tree::erase).
4. Left out until released: 0x00A72380, 0x00AB4690 and engine/CMemoryAllocator.h (account B). blocks/headers.patch is applied without that header.
5. INTELLIGENT_POINTER waits for C3's half; one header block for both.
6. `class pair` to `struct pair` in seven landed names: right, all PDBs have the struct. Each respell takes its users into the same kit.

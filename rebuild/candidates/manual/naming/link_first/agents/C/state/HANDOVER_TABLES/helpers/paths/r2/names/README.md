# Names the readers want changed (main, 2026-12-24)
`python3 $S/r2/names/mk.py chk OBJ...` lists symbols of your objects that a reader renames by a settled line (READY, COMPILED), with old, new, states, reader, number of rows, example row.
A line is a hint, not an order: an old name can be right in your row and wrong in another. What decides is the address the relocation has in Fable.exe: if it is the address of the reader's line, take the new name. NAMES.tsv has all lines, the open ones too. main builds it again when R1, R3 and R5 have stopped.

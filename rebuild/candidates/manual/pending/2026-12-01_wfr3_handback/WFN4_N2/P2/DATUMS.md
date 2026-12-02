# Datums (WN4B N2)

One datum is respelled: 0x0143BB3C, a libpk CString in .bss.
- Built by the dynamic initializer 0x01224B60 (`_$E1`: CString(const char*) on the empty literal 0x0122D70E, then atexit of the thunk
  0x0122AE00, which calls ~CString on it).
- Its only other reference is 0x00C1EC60 (?Get@T@@QAEHXZ), which returns its address; HEAD baked the address as an immediate (vland MATCH,
  purity baked_address), the new row binds it as a symbol (RELOCATION_MATCH, one DIR32 at the baked immediate).
- Name: ?g_EmptyCString@@3VCString@@A, best-evidence (basis `style`, DESCRIPTIVE.tsv), in place of the address placeholder
  ?g_CString_0143bb3c@@3VCString@@A (RN-B3-2). No PDB / FSE / SDK / string names it. Not g_EmptyString: that is the landed name of the
  char[] at 0x0129AAF4 (one name, one address). RULINGS_NEEDED RN-WN4B-3.
- Table: replace ?g_CString_0143bb3c@@3VCString@@A -> ?g_EmptyCString@@3VCString@@A at 0143bb3c (witness 01224b60). Source census: the
  three run rows are the only emitters of the old spelling.
- Tracker: 0143bb3c standin -> agree_descriptive, which needs the 0143bb3c DESCRIPTIVE line applied by hand (apply_records.py adds only
  rows.txt addresses).
DATUM_WITNESSES.tsv: no line. The datum-witness sidecar only closes a row when each listed datum is agree_pdb; this datum is descriptive,
so a line would hold 0x00C1EC60 open rather than close it, and its pair is already witnessed in the table by 0x01224B60.

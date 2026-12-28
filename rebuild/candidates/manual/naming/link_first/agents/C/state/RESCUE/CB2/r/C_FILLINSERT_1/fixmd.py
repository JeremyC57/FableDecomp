import re,sys
f='/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits/C_FILLINSERT_1/README.md'; t=open(f).read()
def r(a,b,n=1):
    global t
    assert t.count(a)==n,(t.count(a),a[:90]); t=t.replace(a,b)
r('| SOURCE? |','| STLport 4.6, stl/_vector.h line 370 (public); only the access changes |',7)
r('Six rows outside the kit change the name they call** without a change in their texts:','Six rows that are not among the 30 change the name they call** without a change in their code:')
r('\n108 rows. 13 functions take another name;','\n107 rows are in the kit, and 40 of them have a changed source file. 30 of the 40 are the work of this kit. The other ten, 0x0067DF60, 0x0067E4E0, 0x0067E5F0, 0x0067E720, 0x0067E870, 0x0067EA30, 0x0067EC70, 0x0067F220, 0x0067F3A0 and 0x0067F430, get one comment line from the kit builder, `// Flags: /O2 /Oy /W3 /Gr`, which says what their catalog flags are at HEAD. The same line goes into 0x0067EF00, 0x00B96280 and 0x00BCDEE0, and a `// Leaf:` line into 0x00BCD660. The files of the other 67 rows stay as they are. 62 of them are homes of functions of which an object of the 40 holds a copy (OWNERS.tsv), five are callers whose binding line takes the new name (TABLE_CHANGES.tsv: 0x007B00C0, 0x007B9EC0, 0x00A90D60, 0x00B1A870, 0x00B22670); the checks read them along.\n\n13 functions take another name;')
i=t.index('**Class tables, slots before and after.**'); j=t.index('**Renamed homes.**',i); assert '| 0x' not in t[i:j]; t=t[:i]+t[j:]
r('- Descriptive names: 5, each with its basis in DESCRIPTIVE.tsv.','- Descriptive names: five new lines and two with the new spelling (0x009D3A20, 0x00A97F70), each with its basis in DESCRIPTIVE.tsv.')
r('all outside the kit, are 0x0067F220','none of them among the 30, are 0x0067F220')
r('Rows outside the kit that still call one of these functions by another name','Rows that still call one of these functions by another name')
r('COPIES DIFFERENT, NEW 4;','COPIES DIFFERENT, NEW 4 (the four unused copies of PK_DEBT.tsv, see on top);')
r('NONAME lines 5','NONAME lines 5, all five the call of _M_fill_insert 0x0075BB00 in copies of resize by its public name, which HEAD does not have yet')
r('\n13 functions take another name;','\n0x005790FC (std::uninitialized_fill_n for ExperienceSpendInfo) comes along with its text as it is: C_SHARED_1B gave it the switch FABLE_RETAIL_CHUNK_READER_PASS29, under which stlport/fable_containers.h makes _M_fill_insert protected, and this kit takes those lines out; the row does not use the function and its object is the same. The comment at the switch FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33 in stlport/fable_containers.h, which now also names 0x004F9DF8 (CCardPositionsDef), belongs to C_CARDPOS_1; no line of code changes there.\n\n13 functions take another name;')
r('107 rows are in the kit','108 rows are in the kit'); r('The files of the other 67 rows','The files of the other 68 rows')
open(f,'w').write(t)

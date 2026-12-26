"""final.py : the check lines of C_PRIMTAB_4's README that were read by hand (26 Dec), after shaseq.sh; stops when a line is not there or the counts are others"""
p='/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits/C_PRIMTAB_4/README.md'; t=open(p).read()
def r(a,b):
    global t
    assert t.count(a)==1,(a[:60],t.count(a)); t=t.replace(a,b)
r('NONAME lines 2.','NONAME lines 2: both are the call of the deleting destructor 0x00BDB220 to 0x00B3EB90 under its new name, in the objects of 0x00B3EB90 and 0x00BDB080; the kit itself gives the home that name.')
r('call sites 4 groups to look at 2','call sites 4, groups to look at 2: 0x00B33B50 calls the constructors 0x00BC5570 and 0x00BC61F0 and has no census entry. Its HEAD text was compiled and calls both by the names that the kit has')
r('- Pre-check with all steps','- Header text (`hdreq.py`): 11 edited headers, 625 including rows; the text after the preprocessor changes in 0 rows outside the kit.\n- The rows built are the rows claimed: 25 (21 with new text, 4 that join).\n- The objects of 0x00B7A8B0 and 0x00B7AE00, which reach 0x00B6EDF0 through two files, were read: both constructors and both deleting destructors are equal to Fable.exe.\n- Members against the PDBs: one class with names left out, `CEngineLocalDetailGenerator`: Fable.exe has 12 bytes at +0x18 where Ego_r.pdb has 0x40 bytes of members (`DisplacementTable` to `OldCameraPos`); the header leaves them unnamed.\n- Pre-check with all steps')
open(p,'w').write(t)

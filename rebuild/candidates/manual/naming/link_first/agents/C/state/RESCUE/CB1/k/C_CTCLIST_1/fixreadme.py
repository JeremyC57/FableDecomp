# fixreadme.py: the hand-written README parts that depend on the built kit (run once, after fillauto.py); the numbers are those of the first build (sha 803c183878) and are compared with the logs again
import os
L=os.environ['L'];p=L+'/k/C_CTCLIST_1.README.md';t=open(p).read()
R={'COPIES':'usedcopies.py: 4 used copies differ from their home, all four in 0x00804020 and all as at HEAD (0x006A7270 0x008060C0 0x00806CF0 0x008092D0, see Open work); in the other 37 rows none does. 4 unused copies differ: three are the same as in the HEAD objects (0x00804020: 0x00434740 and 0x0059422B; 0x0065B400: 0x004AC8A0, a jump to a tree destructor), the fourth is the copy of 0x0059422B in 0x008039A0 (above, "One copy differs and is not used").',
'SELG':'17 homes go from strong to pick-any. 6 are functions of STLport templates (0x004B8920 0x004DB72D 0x004DBB6D 0x004DD487 0x004E4082 0x00512870), 6 are deleting destructors (0x004E0064 0x004E0122 0x004E1023 0x004E1261 0x004E37A3 0x004E74DC), which VC7.1 always makes pick-any, and 5 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x004D7A76 0x004E2763 0x004E3EE1 0x004E74F8 0x0075FC40). No other home changes. The new row 0x004E1B46 has no HEAD object to compare with.',
'STEP7B':'No unresolved name and no double definition is gained.',
'SIGS':'it reports one name with another PDB signature, 0x004E1B46: FableWin.pdb lists the constructor of the list without an argument (see Names).'}
for k,v in R.items(): assert t.count('@@'+k+'@@')==1,k; t=t.replace('@@'+k+'@@',v)
a='- **Copies outside the kit (step 6b).**'; assert t.count(a)==1
t=t.replace(a,'- **New differing copies (gate step 5).** 0x00804020 has copies with names from an unnamed namespace, so the gate needs the change beae3e4bac of 2026-12-27. With it this row gains 0 differing copies and 4 copies without an address, all listed, not used (`begin` and `end` of vector<CTargetPoint>, and `operator==` and the deleting destructor of CTargetPoint). Its 18 copies that differ from Fable.exe, or that it uses and that have no address, are IDENTICAL to those of the HEAD object. In the other rows the only new differing copy is the one of 0x008039A0 above.\n'+a)
a='No line: the build proved all 37 rows that have a HEAD object.'; assert t.count(a)==1,'LEFT'
t=t.replace(a,a[:-1]+'; the new row 0x004E1B46 has none and is compared with Fable.exe only.')
c=[l for l in open(L+'/k/C_CTCLIST_1/harm/README.md').read().splitlines() if l.startswith('- Cures tried for')]; assert len(c)==1
t=t.rstrip('\n')+'\n\n## Cures tried\n\n'+c[0]+'\n'
open(p,'w').write(t)

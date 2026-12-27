# fixreadme.py: README parts written by hand after fillauto.py (run once)
import os
L=os.environ['L'];p=L+'/k/C_HEROCOMBAT_1.README.md';t=open(p).read()
R={'COPIES':'usedcopies.py: 0 used copies differ from their home. Two unused copies differ, both the same as in the HEAD objects (comdat_cmp.py: IDENTICAL): the constructor 0x0045368C in 0x006765A0 (above) and the assignment of CHeroAbilityStatWeight 0x0046230E in 0x00461F7C.',
'SELG':'24 homes go from strong to pick-any. 6 are functions of STLport templates (0x00450EBB 0x00450F08 0x00451739 0x0045177A 0x0045324F 0x0045326D), 7 are deleting destructors (0x004549CE 0x00454A00 0x00454A32 0x00454A64 0x00454A96 0x00458D23 0x00459B57), which VC7.1 always makes pick-any, and 11 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py: the functions of the table above (0x00458AA7 0x00461F7C 0x00458C19 0x00462451 0x004625FD 0x00462E2D 0x00461BB7 0x00739760 0x0045368C 0x00453698 0x00453E51). No other home changes. The two new rows have no HEAD object to compare with.',
'STEP7B':'No unresolved name and no double definition is gained.',
'SIGS':'no name with another PDB signature.'}
for k,v in R.items(): assert t.count('@@'+k+'@@')==1,k; t=t.replace('@@'+k+'@@',v)
a='No line: the build proved all 55 rows that have a HEAD object.'; assert t.count(a)==1
t=t.replace(a,a[:-1]+'; the two new rows have none and are compared with Fable.exe only.')
open(p,'w').write(t)

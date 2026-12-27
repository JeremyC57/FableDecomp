# fixreadme.py: README parts written by hand after fillauto.py (run once)
import os
L=os.environ['L'];p=L+'/k/C_HEROEXP_1.README.md';t=open(p).read()
def sub(a,b):
    global t
    assert t.count(a)==1,a; t=t.replace(a,b)
sub('@@COPIES@@','usedcopies.py: 0 used copies differ from their home. One unused copy differs, the same as in the HEAD object (comdat_cmp.py: IDENTICAL): 0x005812AE `CTCHaste::SetActionSpeedMultiplier` in 0x0078B410. Only the debug section .debug$F refers to it.')
sub('@@SELG@@','One home goes from strong to pick-any: 0x00478132, the assignment of CHeroStatsDef. The records of the class in Ego_r.pdb (0x17BCA) and FableWin.pdb (0x18536) mark it compiler-generated, so it is not declared and VC7.1 writes the whole body; the 507 bytes equal Fable.exe. It stands in HOME_CHANGE.tsv and needs its line on the MAY list of home_change.py. Its one caller is the jump of `Copy` 0x0047812D (at 0x0047812D itself), whose object has the only other copy, IDENTICAL to the home. The other 71 homes keep their selection.')
sub('- **Call targets (step 4c).** @@CALLT@@\n- **Things (ROWDATA).** @@ROWDATA@@\n','- **Called functions with another name at home (calltgt.py).** None: 236 functions compared.\n')
sub('@@SIGS@@','no name with another PDB signature.')
sub('- **Tables.** 0 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).','- **Tables.** No object of the kit holds a class table, and no function of the kit stores one.')
sub('No unresolved name and no double definition is gained.','No unresolved name and no double definition is gained. The objects of the kit have 4 double definitions together, those of HEAD 9 (Open work names them).')
open(p,'w').write(t)

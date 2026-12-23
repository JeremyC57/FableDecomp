exec(open('LANEROOT/p9_b6/tools/fixcommon.py').read())
import re
exec(open('LANEROOT/p9_b6/k76/names.py').read())
C=open(W2+'../build_candidates.ps1',encoding='utf-8-sig').read()
def mod(a): return re.search(r"Module = '([^']*)'",C[C.index("Address = '%s'"%a):])[1]
oracle([(a,c+'::'+f) for a,(c,f) in sorted(N.items())]+[('01223d40',"`dynamic initializer for 'CAFile::DebugReadOnlyDrives''"),('012240c0',"`dynamic initializer for 'NProfileTimer::ProfilingInfo''"),('0122a4f0',"`dynamic atexit destructor for 'CAFile::DebugReadOnlyDrives''"),('0122a7c0',"`dynamic atexit destructor for 'NProfileTimer::ProfilingInfo''")])
catalog([(a,mod(a),c,'an STLport template instance (README)' if c.startswith('std') else 'the PDB name (README)') for a,(c,f) in sorted(N.items()) if mod(a)!=c]+[('009d3e80',mod('009d3e80'),T['sy'][0],'an STLport template instance (README)')])
wr('CATALOG_EDITS.tsv',rd('CATALOG_EDITS.tsv')+open('LANEROOT/p9_b6/k76/CATALOG_EDITS.tsv').read().split('\n',1)[1])
descriptive(put=desc('k76'))
findings2([l.split('\t')[0] for l in open('LANEROOT/p9_b6/k76/HAND.tsv').read().split('\n')[1:] if l],{
 '0098d120':('split_unknown','agree_std','its one name is the STLport instance now'),
 '0098dbe0':('standin','agree_pdb','the PDB lists this map destructor'),
 '009d7430':('split_unknown','agree_descriptive','one name; its descriptive line'),
 '00ae4ea0':('split_unknown','standin','one name; its element type is still an unproven record'),
 '00ae4ee0':('split_unknown','standin','one name; its element type is still an unproven record'),
 '00af0710':('split_pdb_multi','agree_descriptive','one name; its descriptive line')})
descmoves('k76')
logs('k76/OUTDIFF.txt')
selfleaf(['009a7b70','00abcc20','00ac4150','00ae37d0','00ae81f0','00ae83d0'])
diffcopy('k76')
nohome('B_BANKTREES_1',[('??_GCVillageTaskPatrol@@UAEPAXI@Z','0065eea0','slot 0 of the class table 0x0125A900 that the constructor 0x0065EE66 stores; the row 0x0065EEA0 is landed under this name but has no self line; grades EQ')])

P_=rd('PK_DEBT.tsv')
if '009d40b0\t' not in P_:   # the row has this copy with other bytes at HEAD, so the builder does not book it; step 5 counts it
    wr('PK_DEBT.tsv',P_.rstrip('\n')+'\n009d40b0\t??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z\t00a2def0\n')
    T_=rd('T3_ADD.tsv'); l_=[x for x in T_.split('\n') if '00AE7530' in x][0].split('\t')
    wr('T3_ADD.tsv',T_.rstrip('\n')+'\n'+'\t'.join([l_[0],'0x0042AAB3',l_[2],"unreferenced pick-any NEQ copy ??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z changed by row 0x009D40B0 (only its own .debug$F / associative sections refer to it), emitted by 1 row(s): 009d40b0, comdat_cmp IDENTICAL to landed 0x00A2DEF0's copy; booked by hand, HEAD had a copy with other bytes (coordinator ruling 2026-12-18); fix the emitting header text, then drop the debt"])+'\n')

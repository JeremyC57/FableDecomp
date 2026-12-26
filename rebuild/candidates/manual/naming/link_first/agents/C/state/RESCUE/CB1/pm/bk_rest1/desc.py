import os
L=os.environ['L']; K=L+'/k/C_TABREST_1'
open(K+'/DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n')
R=[('006768c0','CCreatureDef','GetSizeofClass','returns 0xE8, the size of the definition class; name from FableWin.pdb (one PDB name set), ?GetSizeofClass@CCreatureDef@@UAEKXZ; slot 20 of the class table 0x0125B43C'),
('006768d0','CCreatureDef',"`scalar_deleting_destructor'",'calls the destructor 0x006768F0, then operator delete when bit 0 of the flags is set; slot 0 of the class table 0x0125B43C (RTTI)'),
('00f36c90','CDynamicObjectHeapBase','~CDynamicObjectHeapBase','stores the class table 0x01301CD4; there is no member to release; name from the PDBs, ??1CDynamicObjectHeapBase@@UAE@XZ'),
('00f36cc0','CDynamicObjectHeapBase','RefCountedReleaseAllHeaps','calls RefCountedRelease for every heap of the global list; name from the PDBs, ?RefCountedReleaseAllHeaps@CDynamicObjectHeapBase@@SIXXZ')]
open(L+'/k/C_TABREST_1.spec.tsv','w').write(''.join('\t'.join(r)+'\n' for r in R))

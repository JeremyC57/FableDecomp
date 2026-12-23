exec(open('LANEROOT/p9_b6/tools/fixcommon.py').read())
selfleaf(['00bfaae0'])
oracle([('005bb32e','std::__default_constructed_aux<CEnginePrimitiveHandle>'),('005bb9e4','std::__default_constructed<CEnginePrimitiveHandle>'),
('00b9ab30','CEnginePrimitiveManagerRepeatedStaticMeshes::AddRepeatedStaticMesh'),('00bf9bc0','CLocalDetailPrimitiveRepeatedMesh::SetupPrimitiveDesc')])
F='the STLport helper is __fastcall and its unit is size-optimised, as the landed 0x005BBFD6 of the same object'
wr('CATALOG_EDITS.tsv','address\tfield\told\tnew\tevidence\n'+''.join(l+'\t'+F+'\n' for l in open('LANEROOT/p9_b6/k56/CATEDITS.tsv').read().splitlines())
+''.join(f'{a}\tModule\tCEnginePrimitiveHandle\tstd\tSTLport 4.6 type_traits.h (README)\n' for a in ('005bb32e','005bb9e4')))
findings2(['005bb32e','005bb9e4','00b9ab30','00bf9bc0'],{}); diffcopy('k56')
logs('k56/OUTDIFF.txt')
shutil.copy('k56/VT_GONE.tsv',OUT+'/VT_GONE.tsv')

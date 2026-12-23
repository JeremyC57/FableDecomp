CB='one-source:caller-binding'
PV='std::pair<unsigned long,C3DVector>'
SO='STLport 4.6 _algo.c over '+PV+' with CParticleUpdateParameters::CParticleUpdateCCompareVector; the sort 0x0076C000 is bound under this type by CParticleUpdateParameters<unsigned long,unsigned long>::Update 0x0076C750'
T=[('0046fee9','CAppearanceModifierGraphics','TransferBinaryIn','Ego_r.pdb and FableWin.pdb; landed caller 0x0046FE40',None),
('0046ffd0','std::vector<CAppearanceModifierGraphics::CEntry>','resize','its callees erase 0x00470019 and _M_fill_insert 0x0047005B are landed under this element type; caller 0x0046FEE9',CB),
('00579ef5','std::vector<CTCInventoryExperience::ExperienceSpendInfo>','resize','its callees erase 0x005798A3 and _M_fill_insert 0x00579B3C are landed under this element type; caller 0x00579F8A',CB),
('00579f8a','std::vector<CTCInventoryExperience::ExperienceSpendInfo>','resize','Ego_r.pdb and FableWin.pdb, the one-argument overload; caller CTCInventoryExperience::OnCreate 0x0057713F',None),
('00769420','std','__unguarded_linear_insert',SO,CB),
('00769ac0','std','__unguarded_partition',SO,CB),
('00769c70','std','__unguarded_insertion_sort_aux',SO,CB),
('0076aae0','std','__linear_insert',SO,CB),
('0076aec0','std','__insertion_sort',SO,CB),
('0076be30','std','__introsort_loop',SO,CB),
('0076c000','std','sort',SO,CB),
('00abea40','std::vector<C3DVertexBlend2>','erase','its caller C3DGroup2::Resize 0x00AC41D0 passes the result to _M_fill_insert 0x00AC42F0, landed under this element type',CB),
('00ac41d0','C3DGroup2','Resize','Ego_r.pdb and FableWin.pdb; landed caller CParticleProgram::ReadGroups 0x00AE3A60',None)]
WHY={}

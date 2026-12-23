D='one-source:caller-binding'; P='std::pair<EHeroMorphType, CTextureMorphEntry>*'; L='CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry>'
T=[
('00819940','std','__unguarded_linear_insert<%s, %s, %s >'%(P,P[:-1],L),'the landed __final_insertion_sort 0x0081D340 of this element reaches it through __unguarded_insertion_sort_aux 0x0081A8B0',D),
('0081a8b0','std','__unguarded_insertion_sort_aux<%s, %s, %s >'%(P,P[:-1],L),'the landed __final_insertion_sort 0x0081D340 binds this address under this spelling',D),
('0081b2a0','CTextureMorphs','Add','Ego_r.pdb and FableWin.pdb',None),
('0081bda0','std','__linear_insert<%s, %s, %s >'%(P,P[:-1],L),'its only caller is __insertion_sort 0x0081C490 of this element',D),
('0081c490','std','__insertion_sort<%s, %s >'%(P,L),'its only caller, the landed __final_insertion_sort 0x0081D340, binds this address under this spelling',D),
('0081d620','std::vector<std::pair<EHeroMorphType, CTextureMorphEntry> >','push_back','its callee 0x0081C890 is landed as _M_insert_overflow of this vector; called by CTextureMorphs::Add 0x0081B2A0',D),
('0081e030','std','sort<%s, %s >'%(P,L),'its callees 0x0081DB70 and 0x0081D340 are landed with this element',D),
('0081e150','CVectorMap<EHeroMorphType, CTextureMorphEntry, %s >'%L,'Sort','FableWin.pdb',None),
('0081d7d0','CVectorMap<EHeroMorphType, CTextureMorphEntry, %s >'%L,'Insert','FableWin.pdb',None),
('0081e1b0','CVectorMap<EHeroMorphType, CTextureMorphEntry, %s >'%L,'Update','FableWin.pdb',None)]
WHY={}

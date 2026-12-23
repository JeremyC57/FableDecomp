exec(open('/opt/fable_lane/p9_b6/tools/fixcommon.py').read())
T='an STLport template instance (README)'; V='the class is CVectorMap (README)'
O=[('0042ae0e','std::_Rb_tree::_M_lower_bound'),('0047536c','std::_Rb_tree::erase'),('004753b1','std::distance'),('0047547d','std::_Rb_tree::_M_lower_bound'),('004754c6','std::_Rb_tree::_M_upper_bound'),
('00475d07','std::_Rb_tree::_M_lower_bound'),('00475d50','std::_Rb_tree::_M_upper_bound'),('00513420','std::_Rb_tree::find'),('00593375','std::_Rb_tree::_M_lower_bound'),
('00819fd0','CVectorMap<unsigned long, CSkeletalMorphs::CEntry>::UpperBound'),('0086a8d0','CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph>::UpperBound'),
('008839e0','std::_Rb_tree::find'),('009b2190','CVectorMap<unsigned long, CDefClassBase::CSubDefInfo>::UpperBound'),
('009d2ba0','std::_Rb_tree::_M_lower_bound'),('00a2ac30','std::_Rb_tree::_M_lower_bound'),('00a2adc0','std::_Rb_tree::find'),
('00cba190','CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >::LowerBound'),('00cba1f0','CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >::LowerBound'),
('00cd367c','std::map::insert'),('00cd39b1','std::map::operator[]')]
oracle(O)
S='std::_Rb_tree<CCharString, pair<const CCharString, long>, _Select1st, less<CCharString> >'
B='CVectorMap<CCharString,CScriptBindingPtr,CCompareString<CScriptBindingPtr> >'
catalog([('0042ae0e','_global','std',T),('0047536c',S,'std',T),('004753b1','_global','std',T),('0047547d',S,'std',T),('004754c6',S,'std',T),('00475d07',S,'std',T),('00475d50',S,'std',T),
('00513420','CRetailTree_ulongkey','std',T),('00593375','_global','std',T),('00819fd0','CVectorMap<unsigned_long','CVectorMap',V),('0086a8d0','CVectorMap<unsigned_long','CVectorMap',V),
('008839e0','CRetailTree_ulongkey','std',T),('009b2190','CVectorMap<unsigned_long','CVectorMap',V),
('009d2ba0','_Tree<std::_Tmap_traits<CCharString','std',T),('00a2ac30','_Tree<std::_Tmap_traits<CCharString','std',T),('00a2adc0','CRetailTree_ulongkey','std',T),
('00cba190',B,'CVectorMap',V),('00cba1f0',B,'CVectorMap',V),('00cd367c','std::map<CCharString,unsigned long,std::less<CCharString> >','std',T),('00cd39b1','std::map','std',T)])
findings2([a for a,_ in O],{}); diffcopy('k44')
logs('k44/DEFINERS.tsv')
P=rd('PK_DEBT.tsv')
if '00cd39b1\t' not in P: wr('PK_DEBT.tsv',P.rstrip('\n')+'\n00cd39b1\t??MCCharString@@QBE_NABV0@@Z\t0042d131\n')   # the row has a copy with other bytes at HEAD, so the builder does not book it; step 5 counts it
T=rd('T3_ADD.tsv')
if '0x00CD39B1' not in T:
    l=[x for x in T.splitlines() if 'row 0x009D2BA0' in x]; assert len(l)==1
    wr('T3_ADD.tsv',T.rstrip('\n')+'\n'+l[0].replace('row 0x009D2BA0','row 0x00CD39B1').replace(' gained by ',' changed by ').replace('booked by respell_batch --pk-debt','booked by hand, HEAD had a 37-byte copy')+'\n')

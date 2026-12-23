exec(open('/opt/fable_lane/p9_b6/tools/fixcommon.py').read())
B='std::_List_base<%s>::~_List_base'
O=[('0053c9bc',B%'NUISystem::CList*'),('006153c0',B%'CThingMarker*'),('0090b7d0',B%'LHNetworkLib::DatagrammPacket*'),('00936910',B%'CThingDeadCreature*'),
('009c6730',B%'CFileInstaller::CPendingWrite'),('009c67d0',B%'CFileInstaller::CActiveRead*'),('00a16cb0',B%'std::pair<long,CNavigatorBase const*>'),
('0065f1fa',B%'CIntelligentPointer<CThingObject>'),('0065f300',B%'CIntelligentPointer<CThingMarker>'),('00660611',B%'CCountedPointer<CVillageTaskHorn>'),
('005bb5ae',B%'CDefPointer<CAppearanceModifierDef const>'),('005f8908',B%'EHeroAbility'),('005f8197','std::_List_base<EHeroAbility>::clear'),('00a17570',B%'CNavQuadTreeMap')]
oracle(O); T='the STLport list base destructor (README)'
L='std::list<%s,std::allocator<%s>>'; M=lambda x:L%(x,x)
catalog([('0053c9bc','std::list<NUISystem::CList*>','std',T)]+[(a,'_global','std',T) for a in ('006153c0','0065f1fa','0065f300','00660611','005bb5ae','005f8908','005f8197')]
+[(a,M(x),'std',T) for a,x in (('0090b7d0','LHNetworkLib::DatagrammPacket*'),('00936910','CThingDeadCreature*'),('009c6730','CFileInstaller::CPendingWrite'),('009c67d0','CFileInstaller::CActiveRead*'),
('00a16cb0','std::pair<long,CNavigatorBase const*>'),('00a17570','CNavQuadTreeMap'))])
cb='one-source:caller-binding'
descriptive(put={'005f8908':('??1?$_List_base@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAE@XZ',cb,'element type from the landed callers 0x005EEFF2 and 0x005F1B10'),
'005f8197':('?clear@?$_List_base@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAEXXZ',cb,'the clear of the list of 0x005F8908'),
'005bb5ae':('??1?$_List_base@V?$CDefPointer@$$CBVCAppearanceModifierDef@@@@V?$allocator@V?$CDefPointer@$$CBVCAppearanceModifierDef@@@@@std@@@std@@QAE@XZ',cb,'element type from the landed caller 0x005B4EBA')})
findings2([a for a,_ in O],{}); diffcopy('k53')
logs('k53/DEFINERS.tsv')

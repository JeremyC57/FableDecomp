exec(open('/opt/fable_lane/p9_b6/tools/fixcommon.py').read())
T='an STLport template instance (README)'; L='std::list<COpinionTransientOffset>'
oracle([('00450855','std::_List_base<COpinionTransientOffset>::clear'),('00450d90','std::_List_base<COpinionTransientOffset>::_List_base'),('00471c79',L+'::_M_create_node'),
('00471c9a','COpinionTransientOffset::COpinionTransientOffset'),('00479359',L+'::size')])
catalog([(a,'_global',L,T) for a in ('00450855','00450d90','00471c79','00479359')]+[('00471c9a','CNearestBuildingWithProperty','COpinionTransientOffset','called by _M_create_node 0x00471C79 (README)')])
findings2(['00450855','00450d90','00471c79','00471c9a','00479359'],{})
logs('k60/OUTDIFF.txt')
diffcopy('k60')

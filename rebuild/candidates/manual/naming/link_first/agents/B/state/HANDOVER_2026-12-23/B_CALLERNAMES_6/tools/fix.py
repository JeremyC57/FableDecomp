exec(open('LANEROOT/p9_b6/tools/fixcommon.py').read())
import re
C=open(W2+'../build_candidates.ps1',encoding='utf-8-sig').read()
def mod(a): return re.search(r"Module = '([^']*)'",C[C.index("Address = '%s'"%a):])[1]
S='an STLport template instance (README)'
oracle([('00475e92','std::vector<C2DVector>::resize'),('00515020','std::vector<CMapInfo>::_M_allocate_and_copy'),('005150e0','std::__copy<CMapInfo *, CMapInfo *, int>'),('00515250','std::__destroy_aux'),
('005190b0','std::copy<CMapInfo *, CMapInfo *>'),('00519800','std::vector<CMapInfo>::reserve'),('00519cd0','std::vector<CMapInfo>::_M_range_insert<CMapInfo *>'),
('0052bd10','std::__copy<NThingManager::CEntityRuntimePersistence::CEntityScriptInfo *, NThingManager::CEntityRuntimePersistence::CEntityScriptInfo *, int>'),
('0059299d','std::_Rb_tree_iterator<std::pair<const long, long> >::operator++'),('005f8c0a','std::__copy_ptrs'),('00672210','std::__copy_backward_ptrs')])
catalog([(a,mod(a),'std',S) for a in ('005150e0','00515250','005f8c0a','00672210')]+[('00475e92',mod('00475e92'),'std::vector<C2DVector>',S),
('0059299d',mod('0059299d'),'std::_Rb_tree_iterator<std::pair<const long,long>>',S)])
descriptive(delete=['005150e0'])
findings2([l.split('\t')[0] for l in open('LANEROOT/p9_b6/k74/HAND.tsv').read().split('\n')[1:] if l],{})
logs('k74/OUTDIFF.txt')
selfleaf([])
diffcopy('k74')

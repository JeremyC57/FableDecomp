# descriptive lines of C_NMIX_24: own names of the kit that stand in no PDB name set, all of them instances of STLport 4.6 templates
_N='; in no PDB name set (egor / fablewin / egod_carved)'
_T={
'0043e060':('_algobase.h fill_n','float* with an unsigned count; vector<float>(n, value) 0x00451701 calls it'),
'0056d130':('_tree.h _Rb_tree::find, a member template on the key','map<long, vector<NUISystem::CMenuEntry*> >; CTCBoastUI::Activate 0x0056AD40 calls it'),
'0065f317':('_list.h list::_M_create_node','CIntelligentPointer<CThingBuilding>; insert 0x0065FCCA calls it'),
'0065fcca':('_list.h list::insert(place, value)','CIntelligentPointer<CThingBuilding>'),
'006604d1':('_list.h list::push_back','CIntelligentPointer<CThingBuilding>'),
}
N={}; GONE={}
ADD={a:('one-source:stlport-member','STLport 4.6 stl/%s for %s%s'%(m,e,_N)) for a,(m,e) in _T.items()}

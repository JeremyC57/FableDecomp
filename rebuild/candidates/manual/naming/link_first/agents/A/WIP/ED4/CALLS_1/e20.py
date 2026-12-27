import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def loop(E,v,L):
    return ('for (std::list<CIntelligentPointer<%s> >::iterator it = %s.begin(); it != %s.end(); ++it) {'%(E,L,L),
     'for (std::_List_node_base* it = %s._M_node._M_data->_M_next; it != %s._M_node._M_data; it = it->_M_next) {'%(L,L)),('%s = *it;'%v,'%s = static_cast<std::_List_node<CIntelligentPointer<%s> >*>(it)->_M_data;'%(v,E))
ed('0065c36e',*loop('CThingAICreature','CIntelligentPointer<CThingAICreature>& person','people'),*loop('CThingBuilding','CIntelligentPointer<CThingBuilding> & building','VillageBuildings'))

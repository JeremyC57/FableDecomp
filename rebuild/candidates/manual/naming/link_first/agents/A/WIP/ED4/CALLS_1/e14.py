import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
t,n=rd(path('0065c36e'))
INC='''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY    // ~_List_base 0x00512890
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL            // bitset<274>::test 0x00410DE0
#include "stlport/fable_containers.h"
'''
def sub(p,r):
    global t
    t,k=re.subn(p,lambda m:r,t,count=1,flags=re.S); assert k==1,p
sub(r'namespace std \{ [^\n]*<bitset>.*?\n\}\n',INC)
sub(r'template <class T> struct SListNode \{.*?\n\};\n',''); sub(r'struct CPeopleList \{.*?\n\};\n',''); sub(r'struct CBuildingList \{.*?\n\};\n','')
P='std::list<CIntelligentPointer<CThingAICreature> >'; B='std::list<CIntelligentPointer<CThingBuilding> >'
for x,y in (('CBuildingList VillageBuildings; ',B+' VillageBuildings; '),('CPeopleList   VillagePeople; ',P+' VillagePeople; '),('CPeopleList people(VillagePeople);',P+' people(VillagePeople);'),
  ('for (SListNode<CIntelligentPointer<CThingAICreature> >* it = people._M_node->_M_next; it != people._M_node; it = it->_M_next)','for (%s::iterator it = people.begin(); it != people.end(); ++it)'%P),
  ('for (SListNode<CIntelligentPointer<CThingBuilding> >* it = VillageBuildings._M_node->_M_next; it != VillageBuildings._M_node; it = it->_M_next)','for (%s::iterator it = VillageBuildings.begin(); it != VillageBuildings.end(); ++it)'%B),
  ('unsigned char _pad_0x93[0xd4 - 0x93];','unsigned char _pad_0x94[0xd4 - 0x94];'),  ('= it->_M_data;','= *it;'),('unsigned char _pad21[0x71];','unsigned char _pad44[0x4e];')):
    assert x in t,x; t=t.replace(x,y)
wr(path('0065c36e'),t,n)

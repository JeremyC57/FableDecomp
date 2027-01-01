"""two.py DIR : 005461d0 and 00546d90 with operator++ over the CUIState map in size code, as the landed 00545f00 has it"""
import os,sys,glob
S=os.environ['S']; d=sys.argv[1]
for a in ('005461d0','00546d90'):
    h=glob.glob(S+'/lanes/ED2/snap/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(h,encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    def r(x,y):
        global t; assert t.count(x)==1,(a,x); t=t.replace(x,y)
    r('#define FABLE_RETAIL_STLP_MAP\n','#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27\n#define FABLE_RETAIL_STLP_MAP\n')
    r('#include "stlport/fable_map.h"\n','''#include "stlport/fable_map.h"
// operator++ over this map is size code in Fable.exe (0x00429CFB, calls 0x004292C0). STLport's text; the walk below expands it all the same. As in the row 0x00545F00.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline std::_Rb_tree_iterator<std::pair<const unsigned long, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<const unsigned long, NUISystem::CUIState> > >&
std::_Rb_tree_iterator<std::pair<const unsigned long, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<const unsigned long, NUISystem::CUIState> > >::operator++()
{
    this->_M_node = _Rb_global_inst::_M_increment(this->_M_node);
    return *this;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
'''); p=d+'/'+h.split('/snap/')[1]; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t.replace('\n',nl))

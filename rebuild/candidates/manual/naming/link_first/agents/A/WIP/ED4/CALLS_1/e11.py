import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
Q=('004b3060','004b33e0','004b3260','004b35e0'); fresh(*Q)
for a in Q:
    t,n=rd(path(a)); i=t.index('struct CSectionNode {'); j=t.index('\n};\n',t.index('return node;',i))+4
    ns='namespace std { template <class T> struct less; '
    t=t[:i]+t[j:]
    t=re.sub(r'namespace std \{ template <class T> struct less;.*\n','',t)
    t=t.replace('#define CQuestManager CQuestManagerDonor\n','#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_SET\n#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY           // _Rb_tree<CCharString>::_M_erase 0x004ABA70\n#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY    // _Rb_tree<CCharString>::insert_unique 0x004AC380\n#define CQuestManager CQuestManagerDonor\n',1)
    t=t.replace('#include "fable_string.h"\n','#include "fable_string.h"\n#include "stlport/fable_map.h"\n',1)
    t=t.replace('    void BuildLoadSections(CSectionSet* sections);   // 0x004B2CA0','    void GetActiveQuestSectionNames(std::set<CCharString>& names) const;   // 0x004B2CA0').replace('BuildLoadSections(&sections)','GetActiveQuestSectionNames(sections)')
    t=t.replace('CSectionSet sections;','std::set<CCharString> sections;').replace('CSectionSet daySections;','std::set<CCharString> daySections;').replace('CSectionSet nightSections;','std::set<CCharString> nightSections;')
    t=t.replace('for (CSectionNode* node = sections.Head->Left; node != sections.Head; node = CSectionSet::Increment(node))','for (std::set<CCharString>::iterator it = sections.begin(); it != sections.end(); ++it)').replace('node->Value','*it').replace('.Insert(','.insert(')
    t=re.sub(r'reinterpret_cast<const std::set<CCharString, std::less<CCharString>, std::allocator<CCharString> >&>\((\w+)\)',r'\1',t)
    t=re.sub(r'extern "C" void\* __cdecl malloc.*\nextern "C" void __cdecl free.*\n','',t)
    t=t.replace('BuildLoadSections','GetActiveQuestSectionNames'); t=re.sub(r" \(this row's CSectionSet is its local\n//   model, passed by reference as that type\)",'',t)
    assert 'CSection' not in re.sub(r'//.*','',t),a
    wr(path(a),t,n)

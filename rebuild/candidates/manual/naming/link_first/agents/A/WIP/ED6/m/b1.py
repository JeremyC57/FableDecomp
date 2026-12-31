"""b1.py : vector rows of 06B on stlport/fable_containers.h. Reads w/06B, writes w/lmB"""
exec(open(__import__('os').environ['S']+'/keep/ED6/m/m1.py').read().split('VEC=')[0].replace('w/06A','w/06B').replace('w/lm','w/lmB'))
def head(a):   # the comment lines on top of the row
    L=rd(a).split('\n'); i=0
    while L[i].startswith('//'): i+=1
    return '\n'.join(L[:i])+'\n'
def D(*k): return ''.join('#define FABLE_RETAIL_%s\n'%x for x in k)
SND=D('DEF_CLASS_BASE','CCHARSTRING','CDEFSTRINGTABLE')
SI='#include "fable_string.h"\n#include "stlport/fable_containers.h"\n#include "engine/CSoundDef.h"\n'
FI=('STLP_VECTOR','STLP_FALSE_TAG_POD','STLP_UNINIT_COPY_FORCEINLINE','STLP_RANDOM_ACCESS_COPY_BACKWARD','STLP_COPY_BACKWARD_FORCEINLINE','STLP_FILL_FORCEINLINE','STLP_UNINITIALIZED_FILL_N_DECL_ONLY','STLP_VECTOR_OVERFLOW_DECL_ONLY','QUICK_MENU_PAIR_CONSTRUCT_PASS27')
SZ='#pragma optimize("y", off)\n#pragma optimize("s", on)\n'
for a,t in(('0046c022','CReverbEnvironmentEntry'),('0046ad59','CSoundBankEntry')):
    wr(a,head(a)+SND+(D('CSOUNDDEF_MUSICSETENTRIES','CSOUNDDEF_ENTRY_VECTORS') if 'Reverb' in t else '')+D(*FI)+SI+SZ+'template void std::vector<%s>::_M_fill_insert(%s*, unsigned int, const %s&);\n'%(t,t,t))
wr('0046aecc',head('0046aecc')+SND+D('QUICK_MENU_PAIR_ALLOCATE_PASS27','STLP_UNINIT_COPY_FORCEINLINE','STLP_UNINIT_FILL_N_FORCEINLINE','QUICK_MENU_PAIR_CONSTRUCT_PASS27')+SI+SZ+'template void std::vector<CSoundBankEntry>::_M_insert_overflow(CSoundBankEntry*, const CSoundBankEntry&, const std::__false_type&, unsigned int, bool);\n')
wr('0045bcf2',head('0045bcf2')+D('STLP_VECTOR_C','STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22','STLP_TRUE_UNINIT_COPY_FASTCALL_DECL','QUICK_MENU_PAIR_ALLOCATE_PASS27')+'#include "fable_compiler.h"\n#include "rebuild_abi.h"\n#include "stlport/fable_containers.h"\n#pragma optimize("s", on)\n#pragma optimize("y", off)\ntemplate unsigned long* std::vector<unsigned long>::_M_allocate_and_copy<const unsigned long*>(unsigned int, const unsigned long*, const unsigned long*);\n')
wr('00477169',head('00477169')+D('DEF_CLASS_BASE','CENVIRONMENTTHEMEDEF_COPY_DECL','STLP_VECTOR_CLEAR_DECL','QUICK_MENU_PAIR_ALLOCATE_PASS27','STLP_UNINIT_COPY_FORCEINLINE','STLP_UNINIT_FILL_N_FORCEINLINE','QUICK_MENU_PAIR_CONSTRUCT_PASS27')+'#include "stlport/fable_containers.h"\n#include "engine/CEnvironmentThemeDef.h"\n'+SZ+'template void std::vector<CEnvironmentThemeDef>::_M_insert_overflow(CEnvironmentThemeDef*, const CEnvironmentThemeDef&, const std::__false_type&, unsigned int, bool);\n')
# --- the theme vector: PDB name of the operator, no stand-in class
TH=D('DEF_CLASS_BASE','CENVIRONMENTTHEMEDEF_COPY_DECL')
t=rd('00472eda'); LF='??4?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@QAEAAV01@ABV01@@Z'
h=re.sub(r'^// Leaf: .*$',lambda m:'// Leaf: '+LF,head('00472eda'),flags=re.M)
wr('00472eda',h+TH+D('STLP_VECTOR_C','STLP_VECTOR_ALLOCATE_COPY_DECL','STLP_COPY_SIZE_FORCEINLINE','STLP_UNINIT_COPY_FORCEINLINE','STLP_DESTROY_AUX_FASTCALL_DECL','STLP_DESTROY_DISPATCH_FORCEINLINE','QUICK_MENU_PAIR_CONSTRUCT_PASS27','STLP_VECTOR_CLEAR_DECL')+'#include "rebuild_abi.h"\n#include "stlport/fable_containers.h"\n#include "engine/CEnvironmentThemeDef.h"\n#pragma optimize("s", on)\ntemplate std::vector<CEnvironmentThemeDef>& std::vector<CEnvironmentThemeDef>::operator=(const std::vector<CEnvironmentThemeDef>&);\n')
# --- owner classes
t=rd('00487cf0'); t=cut(t,'namespace NDisplayView {\nclass CViewBase','\n};\n}\n','#include "engine/NDisplayView_CView3DThirdPerson.h"\n'); wr('00487cf0',t)
for a in ('00647357','00647403'):   # the list header above the optimize pragmas: its iterator base is no template and is compiled with the state at the include
    t=rd(a); t=cut(t,'namespace std {','\n};\n}\n',''); i=t.index('#pragma optimize("y", off)'); wr(a,t[:i]+D('STLP_LIST','STLP_LIST_ERASE_DECL')+'#include "stlport/fable_containers.h"\n'+t[i:])
t=rd('00abcf10'); i=t.index('namespace std {'); j=t.index('\n',i); wr('00abcf10',t[:i]+D('STLP_VECTOR_RESIZE_VALUE_DECL_ONLY')+'#include "stlport/fable_containers.h"'+t[j:].replace('std::vector<long, std::allocator<long> >','std::vector<long>'))
t=rd('005079c0'); t=cut(t,'namespace std {\nstruct _List_node_base','\n};\n}\n',D('STLP_LIST','STLP_VECTOR_RESIZE_VALUE_DECL_ONLY')+'#include "stlport/fable_containers.h"\n')
t=cut(t,'namespace std {\ntemplate <class T> class allocator { };\n','\n};\n}\n','')
wr("005079c0",t.rstrip("\n")+"\n#pragma optimize(\"s\", on)   // the list copies below the row are compiled for size, as their homes are\n")
p,=glob.glob(os.environ['W']+'/rebuild/src/compiled/00/47/*00472e83.cpp'); t=open(p,encoding='latin1',newline='').read().replace('\r\n','\n')
t=cut(t,'struct CEnvironmentThemeDefVector {','\n};\n','#include "rebuild_abi.h"\n#include "engine/CEnvironmentThemeDef.h"\n#include "engine/CArray.h"\n')
t=t.replace('#define FABLE_RETAIL_DEF_CLASS_BASE\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n'+D('CENVIRONMENTTHEMEDEF_COPY_DECL','STLP_VECTOR_ASSIGN'),1).replace('CEnvironmentThemeDefVector TimeTheme;   ','CArray<CEnvironmentThemeDef> TimeTheme; ')
t=t.replace('CArray<CEnvironmentThemeDef>::operator= @ 0x00472EDA','std::vector<CEnvironmentThemeDef>::operator= @ 0x00472EDA (the implicit assignment of the CArray is expanded)')
assert 'DefVector' not in t; q=p.replace(os.environ['W'],'w/lmB'); os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)

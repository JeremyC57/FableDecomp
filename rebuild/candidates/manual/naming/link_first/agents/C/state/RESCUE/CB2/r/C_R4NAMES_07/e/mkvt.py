import re,glob
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_R4NAMES_07/'; G='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/tests/00/'
for a in '0064e8dc 00658240 00651a7e 0064ed06 006579b0 00651904'.split():
    t=open(glob.glob(G+a[2:4]+'/*_'+a+'_test.cpp')[0]).read()
    i=t.index('#include <cstdio>')+len('#include <cstdio>')
    ns='struct' if a not in('0064ed06','006579b0') else 'class'
    if a in('0064ed06','006579b0'):
        fwd='\n#include <vector>\nnamespace NPlayerGui { class CDrawBase; }\ntypedef std::vector<NPlayerGui::CDrawBase*> CDrawList;   // the real second parameter: std::vector<CDrawBase*>&'
    else: fwd='\n#include <vector>\nstruct CDrawBase;\ntypedef std::vector<CDrawBase*> CDrawList;   // the real second parameter: std::vector<CDrawBase*>&'
    t=t[:i]+fwd+t[i:]
    t=t.replace('CPlayerGui* gui, void* list','CPlayerGui& gui, CDrawList& list').replace('CPlayerGui* gui, void* drawList','CPlayerGui& gui, CDrawList& drawList')
    t=t.replace('CPlayerGui* g, void* list','CPlayerGui& g, CDrawList& list').replace('CPlayerGui* g, void* l)','CPlayerGui& g, CDrawList& l)')
    t=t.replace('PlayerGui(gui), DrawList(list)','PlayerGui(&gui), DrawList(&list)').replace('PlayerGui(g)','PlayerGui(&g)').replace('g_gui = g;','g_gui = &g;').replace('g_list = l;','g_list = &l;')
    t=re.sub(r'\bCPlayerGui gui;',"CPlayerGui gui; CDrawList list;",t).replace('CDrawList list; int list;','CDrawList list;')
    t=t.replace('(&gui, 0)','(gui, list)').replace('(&gui, &list)','(gui, list)')
    open(R+'et/'+a+'.cpp','w').write(t)

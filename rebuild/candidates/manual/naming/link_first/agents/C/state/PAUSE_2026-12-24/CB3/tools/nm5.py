# nm5.py: C_SCRIPTNAMES_1 v2: the five constructor rows that join (their local vector had no destructor), as patches with EDITS.tsv and MODEL.tsv in in/C_SCRIPTNAMES_1
import os,sys,difflib; L=os.environ['L']; sys.path.insert(0,L+'/tools'); s=open(L+'/tools/oc5.py').read(); exec(s.split("if __name__")[0]); I=L+'/in/C_SCRIPTNAMES_1'; os.makedirs(I+'/p5',exist_ok=True); E=['row\tedit\tfile']
for a in sorted(G):
    p='rebuild/src/compiled/'+ent[a]['Source']; t=open(p,encoding='latin-1',newline='').read(); assert '\r' not in t
    if a=='00e54310':
        i=t.index('extern "C" void* __cdecl malloc'); h=t[:i].splitlines(1); assert len(h)==15
        h=[x for x in h if 'CQuestScriptObject' not in x]; k=[n for n,x in enumerate(h) if x.startswith('// NScript (sweep 3)')][0]; h=h[:k]
        u=''.join(h)+'''// The class, with its virtual functions and members, is the shared engine/CV_BookCollectingScript.h (C_SCRIPTNAMES_1). The row had a class
//   model of its own, whose vectors had no destructor. The empty body is retail's: every store comes from the bases and the members.
'''+''.join('#define FABLE_RETAIL_%s\n'%x for x in ('NSCRIPT','CCHARSTRING','CLEVELSCRIPTBASE','DEF_CLASS_BASE','CDEFSTRINGTABLE','BASE_OBJECT','CV_BOOKCOLLECTINGSCRIPT_VIRTUALS','CV_BOOKCOLLECTINGSCRIPT_CTOR'))+'''#include "fable_string.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CConversation.h"
#include "engine/CV_BookCollectingScript.h"

namespace NScript {
CV_BookCollectingScript::CV_BookCollectingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
}
'''; n='V_BOOK_HEADER'
    else: u=text(a); n='V_VECTOR_DTOR'
    d=''.join(x if x.endswith('\n') else x+'\n\\ No newline at end of file\n' for x in difflib.unified_diff(t.splitlines(1),u.splitlines(1),'a/'+p,'b/'+p)); f=f'{I}/p5/{a}.patch'; open(f,'w',encoding='latin-1',newline='').write(d); E.append(f'{a}\t{n}\t{f}')
open(I+'/EDITS.tsv','w').write('\n'.join(E)+'\n'); open(I+'/MODEL.tsv','w').write('row\n'+'\n'.join(sorted(G))+'\n')

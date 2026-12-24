"""gd4.py : GetDef kit, part 4 (view4): 008da0f0 (GetDef<CThingObjectDef> only), 005b3c95"""
import os,re,glob,subprocess
W=os.environ['W']; V=os.environ['L']+'/view4/draft/'; os.chdir(W)
def head(a): return subprocess.check_output(['git','show','HEAD:'+glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]],text=True)
def cut(s,a,b):
    i=s.index(a); j=s.index(b,i); return s[:i]+s[j:]
s=head('008da0f0')
s=cut(s,'class CThingObjectDef;\n','class CTCBase;\nenum')
s=s.replace('enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)\n','#include "engine/ETCInterfaceType.h"\n')
s=s.replace('#define FABLE_RETAIL_CRESOURCELIST\n','''#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY   // the pick-any copy = the home 0x0042B040
''')
s=s.replace('#include "engine/CDefPointer.h"\n','#include "engine/CDefPointer.h"\n#include "engine/CThingObjectDef.h"\n#include "engine/CGameDefinitionManager.h"\n',1)
open(V+'008da0f0.cpp','w').write(s)
g={}; exec(open(os.environ['KEEP']+'/GSD/gd3.py').read().split("OFF=")[0],g); D=g['D'].replace('#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // 0x004365B0\n',''); I=g['I'].split('#include "engine/C3DVector.h"\n')[1]
s=head('005b3c95')
P='#pragma optimize("s", on)\n'
s=cut(s,'class CDefString {','#define FABLE_RETAIL_STLP_BITSET_TEST_DECL')
s=s.replace('// NF419 (2026','@N(2026',1); i=s.index('@N'); j=s.index(P)+len(P); s=s[:i]+'#define FABLE_RETAIL_STLP_BITSET_TEST_DECL\n#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSTYPENAME\n#define FABLE_RETAIL_CDEFSTRING_EQUALS\n'+D+I.replace("#include \"engine/CDefClassBase.h\"\n","#include \"engine/CDefString.h\"\n#include \"engine/CDefClassBase.h\"\n")+'enum EAppearanceModifierType { APPEARANCE_MODIFIER_CLOTHING = 2 };\n'+s[j:]
s=s.replace('enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)\n','')
s=s.replace('CLOTHING = 2 };\n#define FABLE_RETAIL_STLP_BITSET_TEST_DECL\n','CLOTHING = 2 };\n'); k='typedef CVectorMap<ETC'; s=s.replace(k,'// The size mode of this row; a template copy takes the state at the end of the file, an inline function the state at its text.\n'+P+k,1)
s=s.replace('''    objectDef.Object = 0;
''','').replace('''    modifierDef.Object = 0;
''','').replace('''            if (modifierDef.Object && --modifierDef.Object->m_refCount == 0)
                modifierDef.Object->Destroy();
''','').replace('''        if (objectDef.Object && --objectDef.Object->m_refCount == 0)
            objectDef.Object->Destroy();
''','').replace('modifierDef->Type ==','modifierDef->AppearanceType ==')
open(V+'005b3c95.cpp','w').write(s)
# 005e4430
s=head('005e4430'); i=s.index('extern "C" void __cdecl free'); k='#pragma auto_inline(on)\n'; j=s.index(k)+len(k)
D5=D.replace('#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY   // the pick-any copy = the home 0x0057FF92\n','').replace('#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME\n','')
D5=''.join(l+'\n' for l in D5.rstrip('\n').split('\n') if 'LOWERBOUND' not in l)
s=s[:i]+D5+'''#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE   // the class body with Graphic (+0x70; its Type byte is +0x7D)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CThingObjectDef.h"
#include "engine/CQuestCardDef.h"
#include "engine/CGameDefinitionManager.h"
'''+s[j:]
s=s.replace('def.P->Type == 5','def->Graphic.Type == 5').replace('''        def.P->Release();
        def.P = 0;
''','').replace('if (PCardDef.P && ','if (PCardDef.Get() && ').replace('''        if (PCardDef.P) { PCardDef.P->Release(); PCardDef.P = 0; }
        PCardDef.P = 0;
''','        PCardDef.Reset(0);\n').replace('#define FABLE_RETAIL_CWIDESTRING\n','#define FABLE_RETAIL_CWIDESTRING\n#define FABLE_RETAIL_CDEFPOINTER_RESET\n').replace('PCardDef = CDefPointer<CQuestCardDef>(card->PDef);','PCardDef = CDefPointer<CQuestCardDef>(card->PDef);')
open(V+'005e4430.cpp','w').write(s)

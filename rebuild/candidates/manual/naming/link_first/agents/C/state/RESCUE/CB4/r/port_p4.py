import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tools')
from portlib import *
import re
p=P('R2P4.orig','C_R2PLAIN_4')
def line(t,start):
    i=t.index(start); return t[i:t.index('\n',i)+1]
def rl(r,start,new,*subs,cuts=()):
    t=open(p.O+r+'.cpp').read(); l=line(t,start); p(r,(l,new),*subs,cuts=cuts)
D='#define FABLE_RETAIL_'
rl('004175e5','template <class T> class CTBaseSingleton {',D+'CTBASESINGLETON_GET_DECL\n#include "engine/CTBaseSingleton.h"\n')
p('0048a1a0',cuts=[('template <class T> class CCountedPointer {',D+'CCOUNTEDPOINTER_RESET_DECL_ONLY\n#include "engine/CCountedPointer.h"\n')])
B=D+'CTCBASE\n'+D+'CTCPHYSICSBASE\n#include "engine/CTCPhysicsBase.h"\n'
p('00726750',cuts=[('class CTCPhysicsBase {',B)])
A=D+'CCREATUREACTIONBASE\n'+D+'CCREATUREACTIONBASE_SETANIMATION\n#include "engine/CCreatureActionBase.h"\n'
p('00891ad0',cuts=[('namespace NPlayerGui {',D+'CDRAWQUESTINFO_ADDBARHEALTH\n#include "engine/NPlayerGui_CDrawQuestInfo.h"\n')])
p('00891c80',cuts=[('namespace NPlayerGui {',D+'CDRAWQUESTINFO_UPDATEMINIGAME\n#include "engine/NPlayerGui_CDrawQuestInfo.h"\n')])
G=D+'CAISTATEGROUPBASE\n'+D+'CAISTATEGROUPBASE_MEMBERS\n'+D+'CAISTATEGROUPBASE_PEEK\n'+D+'CAISTATEGROUPBASE_PEEK_PROTECTED\n#include "engine/CAIStateGroupBase.h"\nstruct CAIStateGroupPeek : public CAIStateGroupBase {             // the base of the flattened class; PeekWorld is protected\n    using CAIStateGroupBase::PeekWorld;                        // 0x008FCFA0\n};\n'
p('00940bd0',('((CAIStateGroupBase*)this)->PeekWorld','((CAIStateGroupPeek*)this)->PeekWorld'),cuts=[('class CAIStateGroupBase {',G)])
Q=D+'DEF_CLASS_BASE\n'+D+'CENGINEPERSISTENTPRIMITIVEBASE\n'
p('00891ad0',cuts=[('namespace NPlayerGui {',''),('class CCharString {',Q+D+'CDRAWQUESTINFO_ADDBARHEALTH\n#include "engine/NPlayerGui_CDrawQuestInfo.h"\n'),('class CWideString {','#include "fable_string.h"\n')]) if 0 else None
p('00891c80',cuts=[('namespace NPlayerGui {',Q+D+'CDRAWQUESTINFO_UPDATEMINIGAME\n#include "engine/NPlayerGui_CDrawQuestInfo.h"\n')])
C=D+'CCHARSTRING\n#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n'+D+'CCHUNKEDFILESUPERCHUNK\n#include "engine/CChunkedFileSuperChunk.h"\n'
for r in ('00ab9c50','00abbf30'):
    p(r,cuts=[('class CCharString {',C),('class CChunkedFileChunk {',),('class CChunkedFileSuperChunk {','')])
CM='''#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "engine/CTCCreatureModeManager.h"
'''
p('00862780',('enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)','#include "engine/ETCInterfaceType.h"'),
 ('namespace NCreatureMode { enum EMode { EMODE_NONE = 0 }; }\nusing NCreatureMode::EMode;\n',''),('class CTCCreatureModeManager { public: class CModeBase; };\n',CM),
 ('(CThingAICreature*)ParentThing;','(CThingAICreature*)&ParentThing;'),('CThing* thing = ParentThing;','CThing* thing = &ParentThing;'),cuts=[('class CTCCreatureModeManager::CModeBase {','')])
p('008ed830',('    int    filler;   // +4\n    SubObj sub;      // +8\n',''),('    CCreatureActionBase::FinishAction();','    CCreatureActionBase::FinishAction();'),('(CBaseIntelligentPointer*)&(this->sub)','(CBaseIntelligentPointer*)&PCreature'),
 cuts=[('class CCreatureActionBase',D+'CCREATUREACTIONBASE\n'+D+'CCREATUREACTIONBASE_PCREATURE\n#include "engine/CCreatureActionBase.h"\n')])
p('00856ac0',cuts=[('class CCreatureActionBase {',D+'CCREATUREACTIONBASE\n'+D+'CCREATUREACTIONBASE_SETANIMATION\n'+D+'CCOMBATACTIONBASE_MELEE\n#include "engine/CCombatActionBase.h"\n')])
C=D+'CCHARSTRING\n#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n'+D+'CCHUNKEDFILECHUNK\n'+D+'CCHUNKEDFILESUPERCHUNK\n#include "engine/CChunkedFileSuperChunk.h"\n'
for r in ('00ab9c50','00abbf30'):
    p(r,cuts=[('class CCharString {',C),('class CChunkedFileChunk {',),('class CChunkedFileSuperChunk {','')])
p('00856ac0',('class CBaseObject;\nclass CBaseObjectPointer;\n',''),cuts=[('namespace std {',D+'CINTELLIGENTPOINTER\n'+D+'CCREATUREACTIONBASE\n'+D+'CCREATUREACTIONBASE_SETANIMATION\n'+D+'CCOMBATACTIONBASE_MELEE\n#include "engine/CIntelligentPointer.h"\n#include "engine/CCombatActionBase.h"\n'),
 ('class CBaseIntelligentPointer {',),('template <class T> class CIntelligentPointer',),('class CCreatureActionBase {','')])
CM=CM.replace('#include',D+'CMODEBASE_NOFRAMES\n#include')
p('00862780',('enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)','#include "engine/ETCInterfaceType.h"'),
 ('namespace NCreatureMode { enum EMode { EMODE_NONE = 0 }; }\nusing NCreatureMode::EMode;\n',''),('class CTCCreatureModeManager { public: class CModeBase; };\n',CM),
 ('(CThingAICreature*)ParentThing;','(CThingAICreature*)&ParentThing;'),('CThing* thing = ParentThing;','CThing* thing = &ParentThing;'),cuts=[('class CTCCreatureModeManager::CModeBase {','')])
p('00856ac0',('class CBaseObject;\nclass CBaseObjectPointer;\n',''),cuts=[('namespace std {',D+'CCHARSTRING\n'+D+'CINTELLIGENTPOINTER\n'+D+'CCREATUREACTIONBASE\n'+D+'CCREATUREACTIONBASE_FULL_MEMBERS\n'+D+'CCREATUREACTIONBASE_SETANIMATION\n'+D+'CCOMBATACTIONBASE_MELEE\n#include "fable_string.h"\n#include "engine/CIntelligentPointer.h"\n#include "engine/CDefPointer.h"\n#include "engine/CCounted'+'Pointer.h"\n#include "stlport/fable_containers.h"\n#include "engine/CCombatActionBase.h"\n'),
 ('class CBaseIntelligentPointer {',),('template <class T> class CIntelligentPointer',),('class CCreatureActionBase {','')])
p('00891ad0',('typedef unsigned short wchar_t;',D+'CCHARSTRING\n#include "fable_string.h"\ntypedef unsigned short wchar_t;') if 0 else ('struct CDisplayEngine_Retail;',Q+D+'CCHARSTRING\n'+D+'CDRAWQUESTINFO_ADDBARHEALTH\n#include "engine/NPlayerGui_CDrawQuestInfo.h"\nstruct CDisplayEngine_Retail;'),
  cuts=[('namespace NPlayerGui {',''),('class CCharString { public:',''),('class CWideString {','')])
p('00696830',cuts=[('template <class T> class CCountedPointer {',D+'CCOUNTEDPOINTER_ORIGINAL_COMPLETE_MEMBERS_PASS22\n#include "engine/CCountedPointer.h"\n')])

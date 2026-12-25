"""gen.py [ROW...]: C_UITABLES_3: UI rows with local copies of a NUISystem class get the shared header; writes src/ROW.cpp"""
import os,re,sys,subprocess
W=os.environ['W']; D=os.environ['L']+'/v12/u3/'
fs={f[-12:-4]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled/00'],cwd=W,capture_output=True,text=True).stdout.split()}
def ctor(c,base,init='',body='',arg='long def',b='def'):
    return '%s::%s(%s)\n    : %s(%s)%s\n{\n%s}\n'%(c,c,arg,base,b,''.join('\n    , '+x for x in init.split('|') if x),''.join('    '+x+'\n' for x in body.split('|') if x))
def cc(c,base,init='',body=''): return ctor(c,base,init,body,'const %s& other'%c,'other')
def dtor(c,body='',inl=''): return '%s%s::~%s()\n{\n%s}\n'%(inl,c,c,''.join('    '+x+'\n' for x in body.split('|') if x))
def help_(c): return '\n// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks\nvoid DestroyOne(%s* component)\n{\n    component->%s::~%s();\n}\n'%(c,c,c)
def dele(c,body=''): return dtor(c,body,'inline ')+help_(c)
def NB(x): return '// the deleting destructor %s expands it\n'%x
Z='CManager::GetInstance()->RemoveObserver(this);'; GD='GetDataFromDef();'; CS='CChangingStateComponent'
H=['DEF_CLASS_BASE','CENGINEPERSISTENTPRIMITIVEBASE','CIVCOUNTEDPOINTER','CENGINEPRIMITIVEHANDLE','CENGINEPRIMITIVEHANDLE_DTOR']; CP=['CCHANGINGSTATECOMPONENT_COPY_CTOR']
LIST=['STLP_LIST','STLP_LIST_BASE_OUTOFLINE']
SI='NoRenderNextFrame(0)|Sprite2DFlag(static_cast<EEngineSprite2DFlag>(2))|GraphicIndex(0)'
CI='StateBeforeLeftClicked(0)|WasLeftClicked(false)|PActionsOnLeftClicked(0)|PActionsOnLeftHeld(0)|PActionsOnLeftUnclicked(0)|StateBeforeRightClicked(0)|WasRightClicked(false)|PActionsOnRightClicked(0)'
HI='StateBeforeHovered(0)|WasHovered(false)|PActionsOnHovered(0)|PActionsOnUnhovered(0)'
SL=['CSPELLCONTAINERLIST_VIRTUALS','CSPELLCONTAINERLIST_OFFSETS','CSPELLCONTAINERLIST_NEXT_SETTERS','CSPELLCONTAINERLIST_VTABLE']
MV=['CMOVIE','CMOVIE_MEMBERS','CMOVIE_FORWARDS','CMOVIE_OVERRIDES']
P={'CSprite':'NUISystem_CSprite','CHoverable':'NUISystem_CClickable','CMovie':'CMovie','CObserver':'NUISystem_CComponent'}
R={ # row: (class, switches, further headers, code)
'0041ab40':('CSprite',H,[],dtor('CSprite','Handle.Clear();')),
'0041b800':('CSprite',H,[],ctor('CSprite',CS,SI,GD)),
'0041b870':('CSprite',H+CP,[],cc('CSprite',CS,SI,GD)),
'0052cc50':(CS,['STLP_LIST','STLP_LIST_BASE_DTOR_DECL_ONLY'],[],NB('0x0052D770')+dtor(CS,'','inline ')+'\n'+ctor(CS,'CComponent')),
'0052cca0':(CS,CP+['STLP_LIST','STLP_LIST_BASE_DTOR_DECL_ONLY','NUISYSTEM_CCOMPONENT_COPY_CTOR'],[],NB('0x0052D770')+dtor(CS,'','inline ')+'\n'+cc(CS,'CComponent')),
'0052ccf0':(CS,LIST,[],dtor(CS)),
'0052d770':(CS,LIST,[],dele(CS)),
'0052d9e0':('CObserver',['COBSERVER_DESTRUCTOR'],[],'CObserver::CObserver()\n    : PreventObservation(false)\n{\n}\n'),

'005408f0':('CEditBox',['STLP_LIST','STLP_LIST_CLEAR_OUTOFLINE'],['CManager'],dtor('CEditBox',Z)),
'00544c10':('CSpellContainerList',SL+['STLP_LIST','CACTION_INLINE_CTOR','CACTION_ORIGINAL_DTOR_DECL_PASS26','CCOUNTEDPOINTER_RELEASEDATA'],['CAction','CManager'],dtor('CSpellContainerList',Z+'|CCountedPointer<CAction> action(new CAction());|action->ActionType = static_cast<EActionType>(0xd3);|CManager::GetInstance()->Action(action);')),
'00548350':('CMovie',H+CP+MV,[],cc('CMovie',CS,'Playing(false)|AttempToPlay(false)',GD)),
'005483c0':('CMovie',H+MV+['CIENGINE','CMOVIE_FREETEXTURES','CVIDEOSYS'],['@engine/CVideoSys.h'],'@Xextern CVideoSys* g_pVideoSys;                              // 0x013B8ABC\n@Y'+dtor('CMovie','Handle.Clear();|if (PParentViewport)|    PParentViewport->ClearHandle();|if (PlayingMovie == this) {|    if (Playing)|        g_pVideoSys->Close();|    PlayingMovie = 0;|    FreeTextures();|    delete g_pVideoSys;|    g_pVideoSys = 0;|}')),
'0054c3a0':('CFrontEndList',['CLISTSTATE_STRUCT'],[],ctor('CFrontEndList','CList')),
'0054da70':('CFrontEndList',['CLISTSTATE_STRUCT'],[],help_('CFrontEndList').lstrip('\n')),
'0054ea00':('CViewport',H[2:],[],ctor('CViewport',CS,'GraphicIndex(0)',GD)),
'0054ea60':('CViewport',H[2:]+CP,[],cc('CViewport',CS,'GraphicIndex(0)',GD)),
'00550190':('CMesh',H,[],ctor('CMesh',CS,'NoRenderNextFrame(0)',GD)),
'00550230':('CMesh',H,[],dtor('CMesh','Handle.Clear();')),
'005541e0':('CMorphingSprite',H+['STLP_LIST','STLP_TREE_MERASE_DECL_ONLY'],[],dtor('CMorphingSprite','for (std::list<CEnginePrimitiveHandle*>::iterator it = Handles.begin(); it != Handles.end(); ++it)|    delete *it;|Handles.clear();')),
'005545d0':('CMorphingSprite',H+['STLP_LIST','STLP_TREE_DTOR_DECL_ONLY'],[],ctor('CMorphingSprite','CSprite','RenderCount(0)',GD)),
'00556350':('CRedefinerList',['CREDEFINERLIST_OVERRIDES','CREDEFINERLIST_PREDEFINERLIST'],[],NB('0x00557360')+dtor('CRedefinerList','if (PRedefinerList == this)|    PRedefinerList = 0;','inline ')+'\n'+ctor('CRedefinerList','CScrollableList','IsActivated(false)|RefreshAfterFade(false)|FadeOutTime(0.0f)|HaveUndefinedControls(false)|PUndefinedWarning(0)|PAcceptButton(0)')),
'00557360':('CRedefinerList',['CREDEFINERLIST_OVERRIDES','CREDEFINERLIST_PREDEFINERLIST'],[],dele('CRedefinerList','if (PRedefinerList == this)|    PRedefinerList = 0;')),
'00558bc0':('CNavButton',['CNAVBUTTON_VTABLE','CNAVBUTTON_COPY_CTOR'],[],cc('CNavButton','CClickable')),
'00558d30':('CNavButton',['CNAVBUTTON_VTABLE'],[],help_('CNavButton').lstrip('\n')),
'0055b460':('CClickable',[],[],ctor('CClickable','CHoverable',CI,GD)),
'0055b4c0':('CClickable',[],[],cc('CClickable','CHoverable',CI,GD)),
'0055b760':('CClickable',['STLP_LIST','STLP_LIST_CLEAR_OUTOFLINE'],[],dtor('CClickable','delete PActionsOnLeftClicked;|delete PActionsOnRightClicked;|delete PActionsOnLeftHeld;|delete PActionsOnLeftUnclicked;')),
'0055ba20':('CHoverable',[],['CManager'],ctor('CHoverable',CS,HI,'CManager::GetInstance()->AddObserver(this);')),
'0055ba80':('CHoverable',CP,['CManager'],cc('CHoverable',CS,HI,'CManager::GetInstance()->AddObserver(this);')),
'0055bc30':('CHoverable',['STLP_LIST','CMANAGER_GETMOUSECURSOR','CMOUSECURSOR_OVERRIDES','DEF_CLASS_BASE','CENGINEPERSISTENTPRIMITIVEBASE','STLP_FIND_IF_INPUT','STLP_FIND_INPUT'],['CManager','CMouseCursor','@stlport/fable_algorithm.h'],
 dtor('CHoverable',Z+'|std::list<CHoverable*>::iterator it = std::find(GAlreadyHovered.begin(), GAlreadyHovered.end(), this);|if (it != GAlreadyHovered.end())|    GAlreadyHovered.erase(it);|CMouseCursor* cursor = static_cast<CMouseCursor*>(CManager::GetInstance()->GetMouseCursor());|if (cursor) {|    bool found = false;|    for (std::list<CHoverable*>::iterator i = GAlreadyHovered.begin(); i != GAlreadyHovered.end(); ++i) {|        CHoverable* hoverable = *i;|        if (hoverable->GetType() == 0x23 @O hoverable->GetType() == 0x29)|            found = true;|    }|    if (!found)|        cursor->TurnToPointer();|}')),
}
SZ=['00544c10']
LEAF={'ctor':'??0%s@NUISystem@@QAE@J@Z','cc':'??0%s@NUISystem@@QAE@ABV01@@Z','dtor':'??1%s@NUISystem@@UAE@XZ','gd':'??_G%s@NUISystem@@UAEPAXI@Z'}
if __name__=='__main__':
    rows=[l.rstrip('\n').split('\t') for l in open(D+'rows.tsv')]; have={r[0] for r in rows}; add=open(D+'rows.tsv','a')
    for a in (sys.argv[1:] or sorted(R)):
        c,sw,hd,code=R[a]; own=code.split('\n\n')[-1] if code.startswith('// the del') else code; lf=LEAF['gd' if 'DestroyOne' in code else 'dtor' if '::~' in own else 'cc' if '& other' in code else 'ctor']%c
        if a=='0052d9e0': lf='??0CObserver@NUISystem@@QAE@XZ'
        o=['// Leaf: '+lf]+['#define FABLE_RETAIL_'+x for x in sw]+['#include "engine/%s.h"'%P.get(c,'NUISystem_'+c)]+['#include "%s"'%(x[1:] if x[0]=='@' else 'engine/NUISystem_%s.h'%x) for x in hd]
        pre=''
        if code.startswith('@X'): pre,code=code[2:].split('@Y')
        open(D+'src/%s.cpp'%a,'w').write('\n'.join(o)+'\n'+pre+'namespace NUISystem {\n'+code.replace('@O','||')+'}\n'+('// VC7.1 gives template members the state at the end of the file\n#pragma optimize("s", on)\n' if a in SZ else ''))
        if a not in have: add.write('%s\t%s\t%s\tnone\n'%(a,c,fs[a]))

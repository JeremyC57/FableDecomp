"""conv.py [ROW...]: C_UITABLES_2: rows with local copies of a NUISystem class get the shared header; writes src/ROW.cpp and adds the row to rows.tsv.
The landed header comment stays, less the lines on the local model (DROP) and with the full leaf."""
import os,re,sys,subprocess
W=os.environ['W']; D=os.environ['L']+'/v12/ui/'
fs={}
for d in ('54','55'):
    for f in subprocess.run(['git','ls-files','rebuild/src/compiled/00/'+d],cwd=W,capture_output=True,text=True).stdout.split(): fs[f[-12:-4]]=f
cls={l.split('\t')[0]:l.split('\t')[1] for l in open(D+'kit2.tsv')}
ENG=['DEF_CLASS_BASE','CENGINEPERSISTENTPRIMITIVEBASE']
FULL=['CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY','CENGINEPRIMITIVEHANDLE_DTOR','DEF_CLASS_BASE','CCHARSTRING','CDEFSTRINGTABLE','C2DVECTOR','C2DBOXF','CUIDEF','CENGINEPERSISTENTPRIMITIVEBASE','CENGINEPRIMITIVEHANDLE','CIVCOUNTEDPOINTER']
TAB=['DEF_CLASS_BASE','CCHARSTRING','CDEFSTRINGTABLE','C2DVECTOR','C2DBOXF','CUIDEF','STLP_LIST','STLP_MAP']
def ctor(c,base,init='',body='',arg='long def',b='def'):
    return '%s::%s(%s)\n    : %s(%s)%s\n{\n%s}\n'%(c,c,arg,base,b,''.join('\n    , '+x for x in init.split('|') if x),''.join('    '+x+'\n' for x in body.split('|') if x))
def dtor(c,body='',inl=''): return '%s%s::~%s()\n{\n%s}\n'%(inl,c,c,''.join('    '+x+'\n' for x in body.split('|') if x))
def help_(c): return '\n// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks\nvoid DestroyOne(%s* component)\n{\n    component->%s::~%s();\n}\n'%(c,c,c)
def dele(c,body=''): return dtor(c,body,'inline ')+help_(c)
Z='CManager::GetInstance()->RemoveObserver(this);'; M=Z+'|CManager::GetInstance()->SetMouseCursor(0);'; GD='GetDataFromDef();'
P='if (PHandle) {|    PHandle->Kill();|    PHandle = 0;|}'
CS='CChangingStateComponent'; CL='CClickable'
DR='PositionBeforeDrag(0.0f, 0.0f)|WasDragged(false)|PActionsOnDropped(0)|PActionsOnDroppedNowhere(0)|SnapBackIfDroppedNowhere(true)|ChangeLayer(false)'
SB='delete PActionsOnDraggedDown;|delete PActionsOnDraggedUp;'; SO='delete PActionsOnLeftClickedAbove;|delete PActionsOnLeftClickedUnder;'
KD=['STLP_LIST','STLP_LIST_BASE_OUTOFLINE']
# row: (class switches besides OVERRIDES, other FABLE_RETAIL switches, other headers, code)
R={
'005460c0':(['CTORS'],[],[],ctor('CComponentContainer',CS)),
'00546f40':([],[],[],ctor('CScrollingComponent',CS)),
'0054c1d0':([],ENG,[],ctor('CListArrow','CSprite')),
'00546d30':(['MEMBERS'],['C2DBOXF'],[],ctor('CTextContainer',CS,'',GD)),
'00546b00':(['MEMBERS'],['C2DVECTOR'],[],ctor('CZoomingComponent',CS,'InputDelay(0.0f)|ScrollingSpeed(0.0f)',GD)),
'00547260':([],[],[],dele('CScrollingComponent')),
'00546f00':([],[],[],dele('CTextContainer')),
'0054c360':([],ENG,[],dele('CListArrow')),
'005465d0':(['CTORS'],[],[],help_('CComponentContainer').lstrip('\n').replace('the expanded destructor','the implicit destructor')),
'00546660':([],[],['CManager'],dtor('CZoomingComponent',Z)),
'00546c20':([],[],['CManager'],dele('CZoomingComponent',Z)),
'0054e3d0':(['MEMBERS'],[],[],ctor('CFrontEndScreen',CS,'PAcceptButton(0)')),
'0054e450':(['MEMBERS'],[],[],dtor('CFrontEndScreen')),
'0055c510':([],ENG+['CMANAGER_MOUSECURSOR'],['CManager'],dtor('CMouseCursor',M)),
'0055c8d0':([],ENG+['CMANAGER_MOUSECURSOR'],['CManager'],dele('CMouseCursor',M)),
'0055c650':([],ENG+['CMANAGER_MOUSECURSOR'],['CManager'],ctor('CMouseCursor','CSprite','','CManager::GetInstance()->AddObserver(this);|ObserveEvent(static_cast<EEvent>(0x19));|CManager::GetInstance()->SetMouseCursor(this);')),
'0055a9c0':([],[],[],ctor('CDraggable',CL,DR,GD)),
'0055aa20':([],[],[],ctor('CDraggable',CL,DR,GD,'const CDraggable& other','other')),
'0055aba0':([],[],[],dtor('CDraggable','delete PActionsOnDropped;|delete PActionsOnDroppedNowhere;')),
'00558fd0':([],[],[],dtor('CDraggableInto','delete PActions;')),
'00559020':([],[],[],dele('CDraggableInto','delete PActions;')),
'00559030':([],[],[],dele('CDraggableInto','delete PActions;')),
'00559040':([],[],[],dele('CDraggableInto','delete PActions;')),
'00559830':([],[],[],ctor('CScrollBar','CDraggable','PActionsOnDraggedUp(0)|PActionsOnDraggedDown(0)|AmountActionsUp(0)|AmountActionsDown(0)|MaxAmountActionsUp(0)|MaxAmountActionsDown(0)',GD)),
'00559a10':([],[],[],dtor('CScrollBar',SB)),
'00559360':([],[],[],ctor('CScrollBarOutside',CL,'PScrollBar(0)|PActionsOnLeftClickedAbove(0)|PActionsOnLeftClickedUnder(0)',GD)),
'00559520':([],[],[],dtor('CScrollBarOutside',SO)),
'00555180':([],['C2DVECTOR'],[],ctor('CScrollableList',CS,'ScrollTimer(0.0f)|PUpArrow(0)|PDownArrow(0)|UpArrowActive(false)|DownArrowActive(false)')),
'005551d0':([],['C2DVECTOR'],[],ctor('CScrollableList',CS,'ScrollTimer(0.0f)|PUpArrow(0)|PDownArrow(0)|UpArrowActive(false)|DownArrowActive(false)','','const CScrollableList& other','other')),
'00541350':(['MEMBERS'],['C2DVECTOR'],[],dtor('CDynamicList')),
'005415f0':(['MEMBERS'],['C2DVECTOR'],[],ctor('CDynamicList',CS,'BInitialised(0)|TopIndex(0)|SelectionIndex(0)|NumVisible(0)',GD)),
'00541870':(['MEMBERS'],['C2DVECTOR'],[],dele('CDynamicList')),
'00543cf0':([],['CPARTICLEEMITTER'],['CParticleEmitter'],dtor('CParticleEffect',P)),
'00544010':([],[],[],ctor('CParticleEffect',CS,'PHandle(0)',GD)),
'005440b0':([],['CPARTICLEEMITTER'],['CParticleEmitter'],dele('CParticleEffect',P)),
'005474c0':(['MEMBERS'],[],[],dtor('CSwappingStateComponent')),
'00547600':(['MEMBERS'],[],[],ctor('CSwappingStateComponent',CS,'',GD)),
'00547ab0':(['MEMBERS'],[],[],dele('CSwappingStateComponent')),
'00545840':(['MEMBERS'],['C2DVECTOR'],['CManager'],dtor('CSpellContainer',Z)),
'00550d50':([],TAB,[],dtor('CTable')),
'005517e0':([],TAB,[],ctor('CTable',CS,'PHorizontalSeparations(0)|PVerticalSeparations(0)',GD)),
'00542330':([],FULL,[],ctor('CIconText',CS,'','NoRenderNextFrame = 0;|GetDataFromDef();|Unavailable = false;')),
'00543b30':([],FULL,[],ctor('CIconText',CS,'','NoRenderNextFrame = 0;|GetDataFromDef();|Unavailable = false;')),
'00545720':(['MEMBERS'],['CCHARSTRING','CDEFSTRINGTABLE','C2DVECTOR','C2DBOXF','CUIDEF','DEF_CLASS_BASE'],['CDefPointer','NUISystem_CUIDef'],'inline void CSpellContainer::GetDataFromDef()\n{\n    CDefPointer<const CUIDef> def = LoadAndReturnDef();\n    PositionOffset = def->PositionOffset;\n}\n\n'+ctor('CSpellContainer',CS,'',GD)),
'005424b0':([],FULL+['CSYSTEMMANAGER','CSYSTEMMANAGER_FONTMANAGER'],['@stlport/fable_algorithm.h','CDefPointer','NUISystem_CUIDef','CSystemManager','CFontBank'],'@FM'+dtor('CIconText','TextHandle.Clear();|DropShadowHandle.Clear();|std::for_each(IconHandles.begin(), IconHandles.end(), std::mem_fun_ref(&CEnginePrimitiveHandle::Clear));|PFont.Reset(0);|GFGetSystemManager()->GetFontManager()->ReleaseFont(LoadAndReturnDef()->Font.GetString());')),
'00558b30':([],KD,[],dtor('CKeyRedefiner','if (g_pSelectedKeyRedefiner == this)|    g_pSelectedKeyRedefiner = 0;')),
}
FMT='class CFontManager {                     // no shared header: only the PDB method this destructor calls\npublic:\n    void ReleaseFont(const CCharString& name);                       // 0x009E2B40\n};\n'
GEN=[(r' \(`__forceinline virtual ~\w+`\)',''),(r' The\n// `new` factory.*?into the TU\.',''),(r' The `new`( \w+| factory)*\n?.*?into the TU\.',''),(r' The `new CParticleEffect\(owner\)` factory.*?into the TU\.','')
 ,(r"; MakeOne's `new` emits the vtable and with it this function \(not part\n//   of the retail body\)",'')]
FIX={
'005474c0':[(r'then the base destructor;\n// Layout','then the base destructor.\n// Layout')],
'0054e3d0':[(r'\+0x15c and PAcceptButton at$','+0x15c and PAcceptButton at +0x168.'),(r'\+0x15c and PAcceptButton at\n','+0x15c and PAcceptButton at +0x168.\n')][:1],
'005440b0':[(r'The model follows the landed constructor 0x00544010\n// \(\S+\): primary base at \+0, interface bases at\n// \+4 and \+0x18, the effect pointer at \+0x15c\.','PHandle is at +0x15c.')],
'00542330':[(r'// Retail00542330,178 bytes.*?NoRenderNextFrame|// Retail00542330,178 bytes.*\Z','// Retail: Fable.exe (TLC, VC7.1) @ 0x00542330, 178 bytes, `ret 4`.\n// Bases (type information of Fable.exe): CChangingStateComponent, CComponent and CUIInterface at +0x00, CObserver at +0x04, CActionParam at +0x18;\n//   vtables 0x012470CC / 0x012470A8 / 0x012470A0.\n// Callees: CChangingStateComponent::CChangingStateComponent(long) 0x0052CC50 (the manifest\'s CDraggableInto is propagated), CWideString::CWideString()\n//   0x0099AED0, CBaseClass::CBaseClass() 0x0099A2D0 (both handles), CIconText::GetDataFromDef() 0x00541FD0.')],
'00543b30':[(r' \(bound as its \?\?_E alias; landed placeholder .*?NAME_FIXES.tsv\)',' (bound as its ??_E alias)'),(r'\n//   CIconText\(long\) 0x00542330 \(.*?big classes\)\.','\n//   CIconText(long) 0x00542330.')],
'0055a9c0':[(r"// Retail NUISystem component model \(Ego_r.pdb minus 0x30.*?\(retail names in NUISystem, the bytes' sizes\)\. ",'// ')],
'00559040':[(r'\(the CHoverable base is 0x30 bytes smaller$','(the CHoverable base is 0x30 bytes smaller).'),][:0]+[(r'0x30 bytes smaller\n','0x30 bytes smaller).\n')],
}
LEAF={'ctor':'??0%s@NUISystem@@QAE@J@Z','dtor':'??1%s@NUISystem@@UAE@XZ','gdtor':'??_G%s@NUISystem@@UAEPAXI@Z'}
DROP=r'Header debt|Local polymorphic|headers for this chain|component bodies past|Bases modelled|modelled locally|modelled by its|No engine header|Plan phase 5|the same model as|partial view|flattened|has the PDB offsets|CCountedPointer model|Model: the landed|model as|polymorphic base chain|for the vtable needs'
os.makedirs(D+'src',exist_ok=True); have={l.split('\t')[0] for l in open(D+'rows.tsv')}; add=open(D+'rows.tsv','a')
SS={l.split('\t')[0]:l.split('\t')[1].strip() for l in open(W+'/rebuild/oracles/self_symbols.tsv') if '\t' in l}
for a in (sys.argv[1:] or sorted(R)):
    c=cls[a]; sw,ex,hd,code=R[a]; s=open(W+'/'+fs[a],encoding='latin-1',newline='').read().replace('\r\n','\n')
    m=re.match(r'(?:\s*//[^\n]*\n|\s*\n)*',s); h=[l.rstrip() for l in m[0].split('\n') if l.strip()]
    ch=[l for l in h if not re.search(DROP,l)]
    leaf=SS.get(a,'')
    if not leaf.endswith('Z'): leaf=(re.search(r'(?m)^// Leaf: (\S+)',s) or [0,''])[1]
    if not leaf.endswith('Z'):
        o='other' in code; leaf=(LEAF['gdtor'] if 'DestroyOne' in code else LEAF['dtor'] if '::~' in code else LEAF['ctor'].replace('J@Z','ABV01@@Z') if o else LEAF['ctor'])%c
    ch=[l for l in ch if not l.startswith('// Leaf:')]; ch.insert(1,'// Leaf: '+leaf)
    t='\n'.join(ch)
    for o,n in GEN+FIX.get(a,[]):
        t2=re.sub(o,lambda m:n,t,flags=re.S)
        if t2==t and (o,n) not in GEN: print('  FIX NOT FOUND',a,o[:60])
        t=t2
    ch=t.split('\n')
    H='CScrollBar' if c=='CDraggable' else c; U=H.upper()
    ds=['#define FABLE_RETAIL_'+x for x in ex]+['#define FABLE_RETAIL_%s_%s'%(U,x) for x in sw]+['#define FABLE_RETAIL_%s_OVERRIDES'%U]
    if c=='CComponentContainer': ds.insert(0,'#define FABLE_RETAIL_CCOMPONENTCONTAINER')
    if c=='CKeyRedefiner': pass
    first=[x for x in hd if x in('CDefPointer','NUISystem_CUIDef')]; hd=[x for x in hd if x not in first]
    hs=[x[1:] for x in hd if x[0]=='@']; hd=[x for x in hd if x[0]!='@']
    inc=['#include "%s"'%x for x in hs]+['#include "engine/%s.h"'%x for x in first]+['#include "engine/NUISystem_%s.h"'%H]+['#include "engine/%s%s.h"'%('NUISystem_' if x=='CManager' else '',x) for x in hd]
    open(D+'src/%s.cpp'%a,'w',encoding='latin-1',newline='').write('\n'.join(ch+ds+inc)+'\n'+(FMT if code.startswith('@FM') else '')+'namespace NUISystem {\n'+code.replace('@FM','')+'}\n')
    drop=[l for l in h if l not in ch and not l.startswith('// Leaf:')]; print(a,c,leaf,'dropped',len(drop))
    if a not in have:
        fl=re.search(r'(?m)^// Flags: (.*)$',s); add.write('%s\t%s\t%s\t%s\n'%(a,c,fs[a],(fl[1].strip() if fl else 'none')))

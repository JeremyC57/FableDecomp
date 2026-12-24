import os; exec(open(os.environ['L']+'/gsd/base.py').read())
a='00646dbd'; s=head(a); m=re.search(r'#include "fable_compiler.h"\n',s); i=m.start(); c=s[:i]; b=s[i:]
j=b.index('namespace NPlayerGui {\n'); tail=b[j:]
tail=tail.replace('CMainGameComponent::Get()->GameState->Paused','CMainGameComponent::Get()->PeekWorld().IsPaused()').replace('itemDef->Graphic;','itemDef->Graphic.BankIndex;')
pre=D('STLP_LIST','CCHARSTRING','DEF_CLASS_BASE','CCLASS','BASE_OBJECT','CDEFSTRINGTABLE','CRESOURCELIST','CRESOURCE','CDEFINITIONMANAGER','CGAMEDEFINITIONMANAGER','CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY','CDEFPOINTER_SETDYNAMICCAST_REREAD','CLOTHING_DEFS','CTCQUESTCOMPLETIONUI_DESCRIPTION','CINVENTORYITEMDEF_TYPENAME_INLINE','CTHING','CWORLD','CWORLD_UPDATEINPUT','CMAINGAMECOMPONENT','CMAINGAMECOMPONENT_WORLD')+I('fable_compiler.h','fable_string.h','stlport/fable_containers.h','engine/CRGBColour.h','engine/C2DVector.h','engine/CSubDefClassBase.h','engine/CDefPointer.h','engine/CThingObjectDef.h','engine/CInventoryItemDef.h','engine/CGameDefinitionManager.h','engine/CDefClassBase_GetSubDef.h','engine/CWorld.h','engine/CMainGameComponent.h')
pre+='''#pragma optimize("y", off)
#pragma optimize("s", on)

class CGraphicDataBank;
class CEnginePrimitivePrepareInfo { public:
    float FrameTime;                                        // +0x00
};

'''
open(g(a),'w').write(c+pre+tail)

"""tree type (class name tuple of the std::_Rb_tree) of an erase function, incl. those whose landed name is a stand-in; second value = evidence"""
from shared_auto import *
import mangle as M
def ty(s): return M.R(s).type()
def tree(K,Vt=None,Cm=None):
    k=ty(K)
    if Vt is None:
        al=M.STD(M.T('allocator',k)); return (M.T('_Rb_tree',k,k,M.STD(M.T('_Identity',k),'U'),M.STD(M.T('less',k),'U'),al),'std')
    v=ty(Vt); ck=('p','Q'+k[1][1],k[2]) if k[0]=='p' else ('c','B',k)
    p=M.STD(M.T('pair',ck,v),'U')
    return (M.T('_Rb_tree',k,p,M.STD(M.T('_Select1st',p),'U'),M.STD(M.T('less',k),'U'),M.STD(M.T('allocator',p))),'std')
VEC=lambda t:'V?$vector@%sV?$allocator@%s@std@@@std@@'%(t,t)
HAND={
 '00824870':(tree('_K','VCThingPosAndOrientation@CScriptedMapBrush@@'),'~CScriptedMapBrush 0082e780 calls it; Ego_r member CScriptedMapBrush::ThingsToMove (+40)'),
 '006efc30':(tree('K','VTSpeechGroupInfo@CombatDialogueManager@@'),'~CombatDialogueManager 006f2f60 calls it; Ego_r member SpeechGroupInfoMap (+0)'),
 '00782fe0':(tree('_K','V?$CIntelligentPointer@VCThing@@@@'),'CTCBoastingCrowdControl ctor/Shutdown call it; Ego_r member HeroCrowdThings (+16)'),
 '004ae490':(tree('J','VCScriptConversation@@'),'checked_delete<CScriptConversationManager> 004ae810 calls it; Ego_r member Conversations (+0)'),
 '00bd8a10':(tree('K','V?$CArray@VC3DVector@@@@'),'the landed map<unsigned long,CArray<C3DVector>>::operator[] 00bd9110 lies between its rows and calls the same tree'),
 '009d3e80':(tree('VCCharString@@',VEC('K')),'the landed insert_unique 009d4380 of this tree lies between its rows'),
 '009aa880':(tree('VCCharString@@','VCContainedBank@NBankFileManager@@'),'~CBankFileManager calls it; the landed _M_lower_bound 009aad60 / insert_unique 009ab870 of this tree lie between its rows'),
 '0056de50':(tree('J',VEC('PAVCMenuEntry@NUISystem@@')),'the landed map<long,vector<CMenuEntry*>> constructor 0056e4a0 lies between its rows'),
 '00510da0':(tree('K'),'CWorldMap::GetSoundThemesUsedInCurrentRegion(set<unsigned long>&) 004fe7f0 calls it'),
 '005e1f30':(tree('VCCharString@@','V?$CIVCountedPointer@VCAnimComponentBase@@@@'),'the landed _M_erase name gives key and value'),
 '0047c6a0':(tree('W4ECategory@CHeroLogBookEntry@CHeroLogBook@@',VEC('VCHeroLogBookEntry@CHeroLogBook@@')),'the landed _M_erase name gives key and value'),
}
def tn(a): # class of a landed member of the tree
    return M.member(selfn[a])[2]
HAND['00569a80']=(tn('0056a370'),'the landed insert_unique 0056a370 of this tree lies between its rows; ~CTCHeroOnlineScoreboard calls it')
HAND['00999e50']=(tn('0099a1f0'),'the landed insert functions 0099a140/0099a1f0 name this tree with their stand-in types: same type kept')
HAND['009d8460']=(tn('009d8410'),'the landed neighbour 009d8410 names a tree with stand-in types')
def ttype(e):
    if e in HAND: return HAND[e]
    n=selfn.get(e,'')
    if '_M_erase@?$_Rb_tree' in n:
        c=M.member(n)[2]
        if c[0][0]=='t' and len(c[0][2])==5: return c,'calls the landed _M_erase of this tree at '+e
    return None,None
if __name__=='__main__':
    # self check: the builder gives the landed spelling of trees whose name is known
    for e in ('006f4c20','004c2950','004507fb','00824830','004aa650'):
        c=ttype(e)[0]; print(e,M.dtor(c)[:120],M.dtor(c) in set(selfn.values()))
    print(M.dtor(tree('PAX','VCRGBColour@@'))==M.dtor(tn('004c2950')), M.dtor(tree('_K'))==M.dtor(tn('00824830')), M.dtor(tree('_K','VCCombatantInfo@@'))==M.dtor(tn('006f4c20')))
    for e,(c,ev) in HAND.items(): print(e,M.Wr().name(c)[:150])

I='/opt/fable_lane/p9_b6/try/lb2/'; O='/opt/fable_lane/p9_b6/k53/thin/'
def go(a,*rs):
    t=open(I+a+'.cpp').read().replace('\r','')
    for x,y in rs:
        assert t.count(x)==1,(a,t.count(x),x[:80]); t=t.replace(x,y)
    open(O+a+'.cpp','w').write(t)
go('01228e44',('out-of-line std::list<NUISystem::CList*> destructor (0x0053C9BC)','out-of-line list base destructor ~_List_base<NUISystem::CList*> (0x0053C9BC)'),
 ('it jumps to ~list<NUISystem::CList*> (FableWin.pdb ??1?$list@PAVCList@NUISystem@@...@std@@QAE@XZ), declared only (FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY): the retail','it jumps to ~_List_base<NUISystem::CList*>, declared only (FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE): the retail'),
 ('and ~list 0x0053C9BC)','and ~_List_base 0x0053C9BC)'))
go('005fbd90',('the out-of-line list destructor 0x006153C0 (manifest "CGuiControlTreePane::SortTreeRecursively" is a\n// propagated twin)','the out-of-line ~_List_base<CThingMarker*> 0x006153C0 (manifest "CGuiControlTreePane::SortTreeRecursively" is a\n// propagated twin)'))
go('00936c70',('#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE\n','#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE   // ~_List_base<CThingDeadCreature*> 0x00936910, called with a visible body\n'))
go('0090aa40',('list<DatagrammPacket*>::~list 0x0090B7D0, list<LSocket*>::~list 0x008F9F50 (twice','~_List_base<DatagrammPacket*> 0x0090B7D0, ~_List_base<LSocket*> 0x008F9F50 (twice'))
go('009c6de0',('out-of-line list destructors 0x009C67D0','out-of-line list base destructors 0x009C67D0'))
go('00a175a0',("whose destructor 0x00A16CB0 is called)","whose base destructor 0x00A16CB0 is called)"),('(list<CNavQuadTreeMap>, +0x24, destructor 0x00A17570)','(list<CNavQuadTreeMap>, +0x24, base destructor 0x00A17570)'),
 ('~list<pair<long, const CNavigatorBase*> > 0x00A16CB0','~_List_base<pair<long, const CNavigatorBase*> > 0x00A16CB0'),('~list<CNavQuadTreeMap> 0x00A17570','~_List_base<CNavQuadTreeMap> 0x00A17570'))
go('00558b30',("the list member's destructor @ 0x00558AA0","~_List_base<EGameAction> @ 0x00558AA0 for the member Keys"),('std::list<EGameAction> Keys;                       //','std::list<EGameAction> Keys;                        //'))
go('006fe780',('cleared (0x0048CA60, labelled "SortTreeRecursively": std::list::clear)','destroyed (~_List_base<C3DVector> 0x0048CA60)'),('std::list<C3DVector> m_lista8;                       //','std::list<C3DVector> m_lista8;                 //'),('std::list<C3DVector> m_listac;                       //','std::list<C3DVector> m_listac;                 //'))
go('007e7030')
go('006866f0',('the out-of-line list dtors 0x00450DAB\n//   (TransientOffsets)','the out-of-line list base destructors 0x00450DAB\n//   (~_List_base<COpinionTransientOffset>, TransientOffsets)'))
go('0065b598',('#include "fable_compiler.h"\n#pragma optimize("s", on)','// The other list members are the shared STLport list too: each destructor call binds ~_List_base of its element type (were the stand-ins ??1CMarkerPointerList and\n//   eight like it). VillagePeople keeps its own model.\n#include "fable_compiler.h"\n#pragma optimize("s", on)'))
go('01229260',('tail call ~list 0x004CC220','tail call ~_List_base 0x004CC220'),
 ('FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE: the destructor 0x01229260 tail-jumps to ~list<CTCBase*> 0x004CC220, FableWin.pdb\n//   ??1?$list@PAVCTCBase@@V?$allocator@PAVCTCBase@@@std@@@std@@QAE@XZ, clear','FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE: the destructor 0x01229260 tail-jumps to ~_List_base<CTCBase*> 0x004CC220,\n//   clear'))
go('008faa80',('the list<C3DVector> destructor 0x0048CA60\n','~_List_base<C3DVector> 0x0048CA60\n'),('and the list<C3DVector> destructor instantiation gets a same-TU noinline body with the','and ~_List_base<C3DVector> has a visible body that is not inlined (the shared header\'s switch), the'))

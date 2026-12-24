"""mkhdr.py: the edited NUISystem headers -> $L/v12/ui/inc/engine: one switch FABLE_RETAIL_<CLASS>_OVERRIDES per class, off by default; every assert keeps its line number (FABLE_STATIC_ASSERT_AT)"""
import os,re
W=os.environ['W']+'/rebuild/include/engine/'; O=os.environ['L']+'/v12/ui/inc/engine/'; os.makedirs(O,exist_ok=True)
A='CCountedPointer<CAction>&'; C='CCountedPointer<CComponent>&'
def v(sig,slot,addr): return '    virtual '+(sig+';').ljust(60)+'// %s 0x%s'%(slot,addr)
P='protected:'; U='public:'
I=lambda a:v('void Initialise()',' 43',a)
D='void Draw(CIEngine&, CEnginePrimitiveHandle*, long, long*, CComponent*)'
# class: (table, switches it takes along, lines)
H={
'CMenuEntry':('0x0124662C',['UPDATE','HP31_DECLS','VSLOTS','ISCLICKABLE','ACTIONPARAMS','ACTIONLISTS','GETACTIONS','GOFORWARD_BACKWARDS'],[I('0053D190'),v('void ChangeState(unsigned long)',' 48','0053D3B0'),
  v('void AddChild(%s)'%C,' 59','0053D150'),v('void AddChildDynamically(%s)'%C,' 60','0053D170'),v('void AddAction(%s)'%A,' 66','0053E180'),v('void AddActionOnSelected(%s)'%A,' 67','0053E210'),
  v('void AddActionOnBack(%s)'%A,' 68','0053E330'),v('void AddPreAction(%s)'%A,' 69','0053E450'),v('void MakeUnavailable()',' 92','0053E0C0'),v('void MakeUnavailableDynamically()',' 93','0053D000'),
  v('void MakeAvailable()',' 94','0053D060'),v('void MakeAvailableDynamically()',' 95','0053D0C0'),v('void OnLeftUnclicked()','147','0053D600'),v('void OnRightClicked()','148','0053D660'),
  P,v('void OnObserverRemove()','109','0053D6C0'),v('void OnHovered()','143','0053D540'),v('void OnUnhovered()','144','0053D970'),U]),
'CFrontEndButton':('0x01249554 and 0x01249530',['HP31_DECLS'],[v('void ProcessEvent(EEvent)','  1','0054DBC0 (CObserver\'s table)'),I('0054DB50'),v('void AddAction(%s)'%A,' 66','0054E1E0'),v('void AddActionOnDelete(%s)'%A,'150','0054E230, the one new slot'),
  P,v('void OnObserverRemove()','109','0054DE70'),v('void OnHovered()','143','0054DC30'),v('void OnUnhovered()','144','0054DCC0'),v('void OnLeftClicked()','146','0054DD50'),v('void OnLeftUnclicked()','147','0054DDB0'),v('void OnRightClicked()','148','0054DE10'),U]),
'CDraggableInto':('0x0124B2D4 and 0x0124B2B0',['+NUISYSTEM_CDRAGGABLEINTO_FORWARDS'],[v('void ProcessEvent(EEvent)','  1','00558D90 (CObserver\'s table)'),v('void AddAction(%s)'%A,' 66','00558F40'),P,v('void ExecuteActions(std::list<CCountedPointer<CAction> >*)','131','00558DE0'),U]),
'CDynamicList':('0x01246E44 and 0x01246E20',['FORWARDS'],[v('void Update(float)','  1','00541020'),I('00540DF0'),v('void RemoveChild(unsigned long)',' 64','00541120'),v('void ProcessEvent(EEvent)','  1','00540E10 (CObserver\'s table)'),
  v('void ResetPositions()','142','005416B0'),v('unsigned long GetSelectedIndex()','143','00540E30'),v('void SetSelectionIndex(unsigned long)','144','00540F50'),v('void ScrollSelectionUp()','145','00540E50'),v('void ScrollSelectionDown()','146','00540EC0'),
  v('void InsertChild(unsigned long, %s)'%C,'147','005414A0'),v('void DeleteChild(unsigned long)','148','00541230'),v('std::vector<CComponent*>& GetScrollingChildren()','149','00540E40')]),
'CParticleEffect':('0x0124735C',['FORWARDS'],[v(D,'  2','00543EE0'),I('00543D30'),v('void ChangeState(unsigned long)',' 48','00543DF0')]),
'CScrollingComponent':('0x012482CC',[],[v('void Update(float)','  1','00546FC0'),v('void UpdatePosition(float)',' 34','00547050'),I('00547160'),v('void ChangeState(unsigned long)',' 48','00547010')]),
'CScrollableList':('0x0124A72C and 0x0124A708',['PROCESSEVENT'],[v('void Update(float)','  1','00555220'),I('00555EB0'),v('void OnActivate()','140','00556200'),v('void OnDeactivate()','141','005562A0')]),
'CZoomingComponent':('0x01247DC4 and 0x01247DA0',['ZOOM'],[v('void Update(float)','  1','00546A50'),I('00546690'),v('void ChangeState(unsigned long)',' 48','005469E0'),v('void ProcessEvent(EEvent)','  1','005467F0 (CObserver\'s table)')]),
'CTable':('0x0124A224',['CONSTRUCT','DRAW','FORWARDS'],[I('00550C60')]),
'CSpellContainer':('0x0124786C',['VSLOTS','VIRTUALS'],[I('00545E60')]),
'CTextContainer':('0x01248064',[],[I('00546D90'),v('void AddChild(%s)'%C,' 59','00546C90')]),
'CSwappingStateComponent':('0x012485AC',['VSLOTS'],[v('void Update(float)','  1','00547380'),I('00547360')]),
'CListArrow':('0x01248F94',['VSLOTS'],[v('void Update(float)','  1','0054C2A0'),I('0054C250'),v('void ChangeState(unsigned long)',' 48','0054C270')]),
'CFrontEndScreen':('0x012497E4 and 0x012497BC',['GETPACCEPTBUTTON'],[I('0054E4B0'),v('void AddActionOnLeftClicked(%s)'%A,' 71','0054E4F0'),v('void ProcessEvent(EEvent)','  1','0054E280 (CObserver\'s table)')]),
'CScrollBarOutside':('0x0124B54C',['SCROLLBAR_PASS26','ONLEFTCLICKED','FORWARDS'],[]),
'CComponentContainer':('0x01247AF4',[],[I('005461D0')]),
'CMouseCursor':('0x0124C22C and 0x0124C208',['PROCESSEVENT_PASS27','GETSIZE_PASS32','GETPOSITION','TURNTO'],[v('void Update(float)','  1','0055C580'),I('0055C560')]),
'CIconText':('0x012470CC',['VSLOTS'],[v('C2DVector GetSize() const',' 23','00543A40'),v('void MakeUnavailableDynamically()',' 93','00543A90')]),
}
def switch(c): return 'FABLE_RETAIL_%s_OVERRIDES'%c.upper()
def run(c,fn=None,anchor=None):
    tab,sw,lines=H[c]; p='NUISystem_%s.h'%(fn or c); b=open(W+p,'rb').read(); nl='\r\n' if b'\r\n' in b else '\n'; L=b.decode('latin-1').replace('\r\n','\n').split('\n')
    # asserts keep their line numbers
    for i,l in enumerate(L):
        m=re.match(r'(\s*)FABLE_STATIC_ASSERT\((.*)$',l)
        if m: L[i]='%sFABLE_STATIC_ASSERT_AT(%d, %s'%(m[1],i+1,m[2])
    S=switch(c)
    if lines:
        k=next(i for i,l in enumerate(L) if re.match(r'\s*virtual ~%s\(\);'%c,l)) if c not in('CDraggableInto','CComponentContainer') else next(i for i,l in enumerate(L) if ('CDraggableInto(long);' in l or 'CCharString, long);      // slot 142' in l))
        blk=['#ifdef '+S,'    // Opt-in (kit C_UITABLES_1): the slots in which %s %s from the base class\'s, as in Fable.exe;'%(('the tables %s differ' if ' and ' in tab else 'the table %s differs')%tab,''),
             '    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change.'+(' It takes the older switches for the other slots along (top of the file).' if sw else '')]+lines+['#endif']
        blk[1]=blk[1].replace('  from',' from'); L[k+1:k+1]=blk
    if sw:
        i=next(i for i,l in enumerate(L) if l.startswith('#define FABLE_ENGINE_')); full=['FABLE_RETAIL_'+(s[1:] if s[0]=='+' else c.upper()+'_'+s) for s in sw]; t=['#ifdef '+S+('' if lines else '   // kit C_UITABLES_1: every slot in which the table %s differs from CClickable\'s'%tab)]
        for f in full: t+=['#ifndef '+f,'#define '+f,'#endif']
        L[i+1:i+1]=t+['#endif']
    open(O+p,'wb').write(nl.join(L).encode('latin-1'))
for c in H: run(c)
# CDraggable and CScrollBar share a header
c='CScrollBar'; p='NUISystem_CScrollBar.h'; b=open(W+p,'rb').read(); nl='\r\n' if b'\r\n' in b else '\n'; L=b.decode('latin-1').replace('\r\n','\n').split('\n')
for i,l in enumerate(L):
    m=re.match(r'(\s*)FABLE_STATIC_ASSERT\((.*)$',l)
    if m: L[i]='%sFABLE_STATIC_ASSERT_AT(%d, %s'%(m[1],i+1,m[2])
i=next(i for i,l in enumerate(L) if l.startswith('    virtual void SetMaxAmountActionsDown')); L[i+1:i+1]=['#ifdef FABLE_RETAIL_CSCROLLBAR_OVERRIDES',v('void AddActionOnDraggedUp(%s)'%A,' 76','005598F0'),v('void AddActionOnDraggedDown(%s)'%A,' 77','00559980'),'#endif']
i=next(i for i,l in enumerate(L) if l.startswith('    virtual void SetSnapBackIfDroppedNowhere')); L[i+1:i+1]=['#ifdef FABLE_RETAIL_CSCROLLBAR_OVERRIDES','    // Opt-in (kit C_UITABLES_1), here and in CScrollBar: the slots in which the tables 0x0124BA94 (CDraggable) and 0x0124B7E4 (CScrollBar) still differed',
 '    // from Fable.exe; Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes FABLE_RETAIL_CDRAGGABLE_ISCLICKABLE along.',v('void AddActionOnDropped(%s)'%A,' 74','0055AA80'),v('void AddActionOnDroppedNowhere(%s)'%A,' 75','0055AB10'),'#endif']
i=next(i for i,l in enumerate(L) if l.startswith('#define FABLE_ENGINE_')); L[i+1:i+1]=['#if defined(FABLE_RETAIL_CSCROLLBAR_OVERRIDES) && !defined(FABLE_RETAIL_CDRAGGABLE_ISCLICKABLE)','#define FABLE_RETAIL_CDRAGGABLE_ISCLICKABLE','#endif']
open(O+p,'wb').write(nl.join(L).encode('latin-1'))
# engine/CText.h (the retail branch with the layout)
p='CText.h'; b=open(W+p,'rb').read(); nl='\r\n' if b'\r\n' in b else '\n'; L=b.decode('latin-1').replace('\r\n','\n').split('\n')
for i,l in enumerate(L):
    m=re.match(r'(\s*)FABLE_STATIC_ASSERT\((.*)$',l)
    if m: L[i]='%sFABLE_STATIC_ASSERT_AT(%d, %s'%(m[1],i+1,m[2])
i=next(i for i,l in enumerate(L) if l.startswith('    virtual void Draw(CIEngine&')); assert L[i+1]=='#endif'
L[i+2:i+2]=['#ifdef FABLE_RETAIL_CTEXT_OVERRIDES','    // Opt-in (kit C_UITABLES_1): the other slots in which the table 0x01249CCC differs from CChangingStateComponent\'s, as in Fable.exe; Ego_r.pdb /',
 '    // FableWin.pdb spellings. Declarations only, no layout change. It takes FABLE_RETAIL_CTEXT_FORWARDS (Initialise, slot 43) along.',
 v('C2DVector GetSize() const',' 23','0054FF30'),v('float CanScroll(bool, C2DBoxF&)',' 88','0054ECB0'),v('void MakeUnavailable()',' 92','0054FF70'),v('void MakeUnavailableDynamically()',' 93','0054FF80'),
 v('void MakeAvailable()',' 94','0054FF90'),v('void MakeAvailableDynamically()',' 95','0054FFA0'),v('C2DVector GetDynamicSize() const','111','0054FF50'),'    '+'void GetDataFromDef();'.ljust(68)+'// not virtual, 0x0054ED90','#endif']
i=next(i for i,l in enumerate(L) if l.startswith('#define FABLE_ENGINE_CTEXT_H')); L[i+1:i+1]=['#if defined(FABLE_RETAIL_CTEXT_OVERRIDES) && !defined(FABLE_RETAIL_CTEXT_FORWARDS)','#define FABLE_RETAIL_CTEXT_FORWARDS','#endif']
open(O+p,'wb').write(nl.join(L).encode('latin-1'))

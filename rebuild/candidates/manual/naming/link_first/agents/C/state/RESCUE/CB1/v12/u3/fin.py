raise SystemExit("done once; src is the final text now, do not run again")
import os,re,sys,textwrap
sys.path.insert(0,os.environ['L']+'/v12/u3'); from cm2 import build; from cm import F,D
def W(s):
    w=textwrap.wrap(s,150,break_long_words=False,break_on_hyphens=False); return ['// '+w[0]]+['//   '+x for x in w[1:]]
H={
'0041a8d0':['NUISystem::CSprite::Initialise() -- initialise the component, then take the size of the default graphic\'s frame from the graphic data bank.','Retail: Fable.exe (TLC, VC7.1) @ 0x0041A8D0, 176 bytes; slot 43 of the CSprite vtable 0x0122F5D4 (RTTI .?AVCSprite@NUISystem@@).','Callees: CChangingStateComponent::Initialise 0x0052C730 (the direct base), CFrontEndManager::Get 0x0041E5F2 and the graphics bank\'s width (slot 21) and height (slot 22) calls; each counted pointer the bank call returns is released by the inline destructor.','Layout: Ego_r.pdb CSprite minus 0x30: Handle +0x15C, Angle +0x164, Width +0x168, Height +0x16C, GraphicIndex +0x178; Size +0xCC.'],
'0054c420':['NUISystem::CFrontEndList::ProcessEvent(EEvent) -- the override of CObserver\'s event handler does nothing.','Retail: Fable.exe (TLC, VC7.1) @ 0x0054C420, 3 bytes (`ret 4`); slot 1 of CFrontEndList\'s CObserver vtable 0x012491FC (RTTI .?AVCFrontEndList@NUISystem@@).','Name: ?ProcessEvent@CFrontEndList@NUISystem@@UAEXW4EEvent@2@@Z stands in Ego_r.pdb and FableWin.pdb.'],
'0059b5c2':['NUISystem::CFrontEndManager::ProcessEvent(EEvent) -- the override of CObserver\'s event handler does nothing.','Retail: Fable.exe (TLC, VC7.1) @ 0x0059B5C2, 3 bytes (`ret 4`); slot 1 of the CFrontEndManager vtable 0x012521A8 (RTTI .?AVCFrontEndManager@NUISystem@@ : CObserver).','Name: ?ProcessEvent@CFrontEndManager@NUISystem@@UAEXW4EEvent@2@@Z stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.'],
'0064e8dc':['NPlayerGui::CDrawScreenFade::CDrawScreenFade(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, the full-fade-drawn flag cleared, one primitive handle reserved.','Retail: Fable.exe (TLC, VC7.1) @ 0x0064E8DC, 42 bytes.','Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65 (pass-through pushes `push [esp+0Ch]` twice: a size TU), vector<CEnginePrimitiveHandle>::resize @ 0x00443F90 (on PrimitiveHandles +0x1c, count 1). Vtable 0x0125A640 (NPlayerGui::CDrawScreenFade).','Layout: Ego_r.pdb CDrawScreenFade (48 bytes): DrawnFullFadeOut at +0x2c, retail +0x28 (the CDrawBase vector is 12 bytes in the shipped build).','Shape: the vtable store and the byte clear sit between the count push / `lea ecx` and the resize call.'],
'00651904':['NPlayerGui::CDrawGuildSeal::CDrawGuildSeal(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, flags and flash cleared, fade built, reminder timer and level-up positions cleared, the level-up graphic read from the GUI def, the message queue built and ten primitive handles reserved.','Retail: Fable.exe (TLC, VC7.1) @ 0x00651904, 104 bytes.','Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65, CFadeInFadeOutBase::CFadeInFadeOutBase() @ 0x00436560 (on +0x30), CPlayerGui::PeekGuiDef @ 0x00438570 (`__fastcall`, no arguments; its +0x1bc word is the guild-seal level-up graphic), queue<pair<CCharString,long>>::queue() @ 0x00656D0B (Messages +0x68), vector<CEnginePrimitiveHandle>::resize @ 0x00443F90 (PrimitiveHandles +0x1c, 10). Vtable 0x0125A6BC.','Layout: Ego_r.pdb CDrawGuildSeal (136 bytes): Enabled +0x2c, ReadyToLevelUp +0x2d, FlashAlpha +0x2e, FlashCycles +0x30, FadeInOut +0x34, ReminderTime +0x50, LevelUpPositions +0x54, LevelUpGraphic +0x64, CurrentMessageEndFrame +0x68, NextMessageDelayEndFrame +0x6c, Messages +0x70; retail 4 lower up to the positions vector and 8 lower after it (12-byte vectors in the shipped build).','Shape: size TU with pass-through base arguments; one zero register (ebx) shared by every integer zero; the positions vector is an inline member constructor stored directly; all members in the initialiser list in declaration order.'],
'00651a7e':['NPlayerGui::CDrawAbilityButtons::CDrawAbilityButtons(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, three columns, two empty primitive handles, empty special-handle and effect vectors, then one effect slot per ability-button effect in the GUI def.','Retail: Fable.exe (TLC, VC7.1) @ 0x00651A7E, 134 bytes.','Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65, CBaseClass::CBaseClass @ 0x0099A2D0 (the handles\' root, vtable 0x01231710), CPlayerGui::PeekGuiDef @ 0x00438570 (`__fastcall`, no arguments), vector<CIntelligentPointer<CParticleEmitter>>::resize @ 0x00657037. Vtables 0x0125A6C8 (CDrawAbilityButtons), 0x0122F598 (CEnginePrimitiveHandle).','Layout: Ego_r.pdb CDrawAbilityButtons (96 bytes): Columns +0x2c, BackgroundPrimitiveHandle +0x30, InteractBorderPrimitiveHandle +0x38, SpecialPrimitiveHandles +0x40, Effects +0x50; retail 4 lower up to the special vector, 8 lower after it (12-byte vectors). The GUI def holds a vector of 0x5c-byte ability-button records at +0x7fc (retail offset).','Shape: size TU; each handle is built through its address in edi (a forced-inline constructor over the out-of-line CBaseClass one), the vectors\' inline constructors store three zeros; the def vector\'s size() is `(last - first) / 0x5c` (`push 5Ch ; pop ecx ; cdq ; idiv`).'],
'005540f0':['NUISystem::CMorphingSprite::Initialise() -- CSprite::Initialise(), then the sprite\'s graphic index is cleared.','Retail: Fable.exe (TLC, VC7.1) @ 0x005540F0, 21 bytes; slot 43 of the CMorphingSprite vtable 0x0124A49C.','Callee: CSprite::Initialise 0x0041A8D0 (direct base call). SpriteGraphicIndex is +0x198 (Ego_r.pdb minus 0x30).'],
'005402c0':['NUISystem::CEditBox::GetTextComponent() -- the first child component whose GetType() answers 6 (text), else null.','Retail: Fable.exe (TLC, VC7.1) @ 0x005402C0, 91 bytes.','Callees: virtual slot 65 GetType (+0x104) of each component.','Shape: the vector of 8-byte counted pointers at +0xb0 is indexed; the count is `(last - first) / 8` re-derived from the members every pass (`sar eax,3`), the empty test is `test eax,0FFFFFFF8h` on the raw byte difference; the loop head is aligned with `lea ecx,[ecx]`; the hit returns the entry re-read through the index.'],
'005401b0':['NUISystem::CEditBox::SetActive(bool) -- turn the edit box on or off, with the class\'s one flag for "an edit box is active" and the input-method window that belongs to it.','Retail: Fable.exe (TLC, VC7.1) @ 0x005401B0; slot 148 of the text component is CText::GetTextWindow, which returns C2DBoxF&.','Layout: Active +0x178 and UsesIME +0x17A (Ego_r.pdb +0x1B8 / +0x1BA less 0x40). IsAnEditBoxActive is the class static 0x013B8AB0 (?IsAnEditBoxActive@CEditBox@NUISystem@@2_NA, both PDBs).'],
}
T0={'00540120':'NUISystem::CEditBox::ProcessEvent(EEvent event) -- while the edit box is active, a character event types the manager\'s last key into it (AddCharacter) and a key event passes it to KeyPressed.'}
G=[('CPlayerGui*, std::vector<CDrawBase*>*','CPlayerGui&, std::vector<CDrawBase*>&'),('CPlayerGui*, vector<CDrawBase*>*','CPlayerGui&, vector<CDrawBase*>&'),('::Resize(long)','::resize(size_type)'),('::Resize ','::resize '),(' (labelled CScrollingViewport::GetDataFromDef)',' (CMesh::GetDataFromDef)')]
SB=[('CStatBarInfo* info','const CPlayerGuiDef& def'),('CStatBarInfo*','const CPlayerGuiDef&'),('CStatBase(info)','CStatBar(def)'),('CStatBase::CStatBase','CStatBar::CStatBar'),('base CStatBar(info)','base CStatBar(def)'),('the shipped CStatBase is','the shipped CStatBar is')]
P={'00654392':SB+[(', so the layout is local','')],'006543af':SB,'006543ff':SB,
'0064cc11':[('CStatBase(CPlayerGuiDef*)','CStatBase(const CPlayerGuiDef&)'),("retail's 12-byte VC6 vectors","retail's 12-byte vectors"),('the sibling copy 0x0065431D is the one CCrimeStatBar calls','the derived CStatBar constructor 0x0065431D calls it')],
'0065431d':[(' (and the landed 0x0064CC11 note calling this "the sibling copy")',''),],
'006579b0':[('length 37 bytes','length 39 bytes')],
'0053fe50':[('CEditBox::AddCharacter(','NUISystem::CEditBox::AddCharacter(')],
'00658020':[('DrawExpressionButton(CEnginePrimitivePrepareInfo*, vector<long>*,','DrawExpressionButton(const CEnginePrimitivePrepareInfo&, std::vector<long>&,'),('Naming wave 31 (family dgp): GetPlayer is','GetPlayer is'),('button-type list fill 0x00657C80','GetExpressionButtonMapping 0x00657C80'),(' on a CDrawBase base; was the invented ?GetPlayer@CDrawAbilityButtonsPC@NPlayerGui@@QAEPAVCPlayer@@XZ',''),(' the def pointer\'s operator= and dtor are __forceinline, the dtor releases',' the def pointer\'s destructor releases')],
'0055b760':[('Layout (Ego_r.pdb less the retail container growth: CHoverable 0x19C -> 0x16C)','Layout (Ego_r.pdb; CHoverable is 0x19C there and 0x16C in retail)')],
'0041b870':[('fastcall `ret 4`','`ret 4`')],'0041ab40':[('The catalog label `CSprite::~CSprite` and the landed 0x0055C510 binding `??1CSprite@@QAE@XZ` drop the namespace.','')],
'0052ccf0':[('; landed caller bindings say ??1CStateList@NUISystem / catalog "SortTreeRecursively"',''),('(already the binding of caller 0x00541870; 0x00549A00\'s "??1CDraggableInto@...QAE" binding of this address is wrong)','')],
'0052d770':[(' (out of line; labelled "SortTreeRecursively")',' (out of line)')],
'0053f120':[(' (was the made-up NUISystem::g_pActiveScrollingViewport)','')],
'0053e950':[(' (was the made-up NUISystem::g_pActiveScrollingViewport)','')],
'0052d9e0':[('; engine/CObserver.h carries the Ego_r.pdb 16-byte set and +0x14','')],
'0059a238':[('NUISystem::CFrontEndManager::Action(const CCountedPointer<CAction>&)','NUISystem::CFrontEndManager::Action(CCountedPointer<CAction>&)'),('(Ego_r.pdb ?Action@CFrontEndManager@NUISystem)','(slot 8 of the vtable 0x012521A8)'),('NF83 (round 7, q11038 binder): Side effect: engine/CCountedPointer.h is now included at global scope first.','')],
'0054a5d0':[('Shape: two identical blocks','Shape: two identical blocks')],
}
def fix(a):
    if a in H: return sum((W(x) for x in H[a]),[])
    o=build(a); s='\n'.join(o)
    # join wraps
    its=[]
    for l in o:
        if l.startswith('//   ') and its: its[-1]+=' '+l[5:]
        else: its.append(l[3:])
    if a in T0: its.insert(0,T0[a])
    r=[]
    for x in its:
        for u,v in G+P.get(a,[]):
            x=x.replace(u,v)
        x=re.sub(r'\s+',' ',x).strip(); x=re.sub(r'(?<=[\w)\]])\s*[,:;=]\.$','.',x); x=re.sub(r'(?<= [=])\.$','.',x).replace(',.','.')
        if len(x)<12: continue
        r+=W(x)
    for u,v in P.get(a,[]):
        pass
    return r
if __name__=='__main__':
    nf=[]
    for a in open(D+'all.lst').read().split():
        if a in ("0041a8d0","0054a5d0","005540f0","0055aef0","0055c560","0053e950"):
            open(D+"fin/"+a+".cpp","w").write(open(D+"src/"+a+".cpp").read()); continue
        if a not in F: continue
        s=open(D+'src/'+a+'.cpp').read()
        c=fix(a); 
        head=os.popen('git show HEAD:'+F[a]).read()
        fl=[l for l in head.split('\n') if re.match(r'// (Flags|Retail-asm|Toolchain)',l)]
        L=s.split('\n'); leaf=[l for l in L if l.startswith('// Leaf')]; body=[l for l in L if not l.startswith('// Leaf') and l not in fl and l not in c]
        while body and not body[0].strip(): body.pop(0)
        if len(leaf)!=1: nf.append((a,'leaf',len(leaf)))
        out=[c[0]]; i=1
        while i<len(c) and c[i].startswith('//   '): out.append(c[i]); i+=1
        out+=leaf+fl+c[i:]+body
        TH={'0053f120':('00/53/NUISystemCScrollingViewport_CScrollingViewport_0053e950.cpp','the destructor 0x0053E950 ??1CScrollingViewport@NUISystem@@UAE@XZ','the deleting destructor of the class, which that unit also emits with its table, calls the destructor, so constructor and destructor must stand in one file'),'0065431d':('00/64/NPlayerGuiCStatBase_CStatBase_0064cc11.cpp','the base constructor 0x0064CC11 ??0CStatBase@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z','the call keeps `def` in edx, which VC7.1 does only when it sees the base constructor in the same file')}
        if a in TH:
            f,w,y=TH[a]; k=[]
            k=out[:len(c)+len(leaf)+len(fl)]
            out=k+W('TU: this function stands in the file of %s: %s. That file is included below with no code of its own here (an Option S thin row).'%(w,y))+['#include "../src/compiled/%s"'%f]
        open(D+'fin/'+a+'.cpp','w').write('\n'.join(out).rstrip('\n')+'\n')
    print(nf)

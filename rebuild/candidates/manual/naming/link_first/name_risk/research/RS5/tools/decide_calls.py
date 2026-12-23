"""decide_calls.py: one answer per CALLS entry. D[i] = (class, group, winner X|P|N, new symbol or '', what)
class: auto (a ready patch/file closes it) | hand | open | right (nothing to change) | forB (one of the 185 or only B rows left)"""
import sys; sys.argv=sys.argv[:1]
import cstate
from cstate import *
from visit import T as VIS
from lists import JOB as LISTS
from simple import J as SIM, new as simnew
THIN=pickle.load(open(ME+'/work/thin.pkl','rb'))
PV=pickle.load(open(ME+'/work/proven.pkl','rb'))
okp=lambda g,a: (g,a) in PV and PV[(g,a)][2]=='equal'
D={}
# written decisions (see REPORT / evidence column)
X={35:'the PDB name; the virtual of CComponent, in its table',42:'STLport template: the row takes the template name',52:'the PDB name; 0x00450BBA destroys a CAnimationEntry in its caller',349:'as entry 52: the row 0x00450BBA becomes ??1CAnimationEntry@@QAE@XZ',
53:'as landed at HEAD',54:'the typed vector of the caller',55:'as landed at HEAD',68:'as landed at HEAD',63:'both names are stand-ins; the caller 0x004B1670 (AddQuestCardEntry) keeps the 16-byte entry list: one type name for both rows',64:'as entry 63',
75:'PDB name; virtual of CHoverable (its table)',410:'as entry 75',76:'PDB name; virtual of CClickable; the class CClickable_Retail is a stand-in',80:'__distance typed by the caller',82:'__distance typed by the caller',83:'__distance typed by the caller',81:'the caller has CThing*; PDB, both sets. The equal 0x006D4CE0, uncalled between the functions of CTCFollowed, gives the name up: ??$IS_THING_DEAD@PBVCThing@@@@YI_NABQBVCThing@@@Z (FableWin, by its neighbours)',
98:'',110:'vector typed by the caller (CDefendingCombatantInfo::CProng*)',118:'_List_base<CAnimSet>::clear; ~list 0x0070B8.. and CAnimSetList use it',421:'as entry 118',139:'STLport template: the row takes the template name',145:'the row wraps the types in a made-up namespace; the caller has the retail types',
147:'as entry 145',149:'as entry 145',156:'basic_string<char,...>::reserve: PDB class name',160:'vector typed by the caller',449:'as entry 160',162:'vector typed by the caller',166:'typed tree name of the caller',170:'both names are wrong: 0x007BED30 writes KnockDown (+0x66) of the shot, between IsToDie and the landed SetDecapitate 0x007BED40; PDB, both sets. CTCPhysicsNavigator::EnableNavigator is 0x00863260; the caller 0x008C89D0 changes its component type too',
189:'STLport template: the row takes the template name',190:'as entry 189',204:'CArray<C3DTriangle2> derives from vector: keep the vector name if the header engine/CArray.h is used, else the caller\'s',384:'the tree of map<long,CScriptConversation>; frees the map in CWorld::Init',
412:'key and value typed by the caller: map<ECategory,CComponent*>',423:'key and value typed by the caller',556:'',57:'both names have stand-in types: one spelling, std::back_insert_iterator<std::vector<CThing*> >',60:'as entry 57'}
P={50:'the PDB name ~map; ~_Rb_tree lies below it: the callers destroy the map',87:'the PDB name of vector<pair<long,long>>::push_back; the caller drops its own vector model for the STLport header',93:'the PDB name bitset<274>::test; the caller drops CBitset for std::bitset<274>',
99:'the function copies a vector<void*>: 4-byte elements, the caller\'s vector<float> copy differs in code from retail; the caller must use the element type of the row',351:'as entry 99',211:'FableWin name GetCurrentPos (retail calls 0x006E1B10)',216:'CArray<T> is an empty public vector<T>: with engine/CArray.h the call goes to vector::operator=',
224:'RTTI: the function is a slot of CEngineLightingManager; the caller 0x00B4A480 is its adjustor thunk',227:'RTTI: slot of CEngineLandscapeMemoryManager; the caller 0x00BDAEC0 is its adjustor thunk',333:'0x005794C3 inserts list<CClass*> nodes: the caller\'s list<long> model takes the element type of the row',
334:'the landed const instantiation: the caller declares LowerBound with the const pointer return of the shared header',354:'same function: the const copy source spelling of the landed row',361:'libpk frees with its own _CodaFree, not operator delete',413:'as entry 216',414:'as entry 216',555:'as entry 216: CArray\'s implicit copy constructor calls vector\'s',
120:'the STLport name is std::for_each (51 landed instances spell ??$for_each@..@std@@); _For_each is Dinkumware\'s: row and caller take ??$for_each@PAPAVCThingCreatureBase@@VCApplyAdditionalImpulseIfInCombatAndTooClose@@@std@@...',
425:'the second for_each of 0x00725B70 applies CApplyAdditionalPlayerImpulseIfTooClose: its functor type is wrong in the caller\'s copy',
337:'these five classes derive from CDefClassBase, not CSubDefClassBase (the constructor called is 0x0042D9E0)',407:'CMultiStaticMeshEntryDef\'s copy calls the copy constructor of CDefClassBase: its base class is CDefClassBase',
415:'the base class constructed is CCreatureAction_SheatheItemToInventory: the derived class declares its own destructor',447:'the base destroyed is CScriptModuleFOVZoom (the class derives from it), not CScriptModuleBase',453:'the base constructed is CAIStateGroup_EnemyCreatureBase; the model of CAIStateGroup_HoverWanderAroundThing needs that base (check the class tree)',
385:'the destroyed object is a CTCBase: CTCDriverBase declares ~CTCDriverBase of its own',411:'~CEngineTextureMorphSet is implicit: declare the member as vector<CEngineTextureMorph>',417:'the CParticleUpdateParameters<unsigned long,unsigned long> of NParticleEngine, not the row\'s own namespace X_006e11f0',
467:'CBufferedFileDataOutputStream\'s own destructor 0x009947A0: declare it out of line in the class',554:'CGPUScratchBufferTextureManager\'s own destructor 0x00F37570: declare it out of line in the class',357:'CNavNavigableLeafNode\'s own destructor 0x00A76A80',358:'~CParticleUpdateParameters<unsigned long,unsigned long> 0x006E2500, not ~CBaseClass',
557:'the static is destroyed by 0x0090B750 (a stand-in name): the row becomes ~_List_base of the element type of 0x0090B750\'s clear',342:'~CScriptedMapBrush, not ~CBaseObject; 00827040 and 0082E600 have patches, 0082E6E0 did not compile in 8 s',329:'the 12 other rows have patches; 008C5E40 did not compile in 8 s',
352:'0x0066A4F0 = ??1CCombatAction_GenericStrikeResponseBase@@UAE@XZ: the row takes the callers\' name',51:'all functions of the table 0x012CA5E0 belong to CSpawnedFunc1<CQ_BountyHuntScript,CScriptThing> (RTTI name): use engine/CSpawnedFunc1.h in 0x00D167C0, 0x00D16BB0 and 0x00D16DC0',
283:'table 0x012E37BC = CSpawnedFunc1<CV_AssassinAttacksScript,CScriptThing> (RTTI name): use engine/CSpawnedFunc1.h',502:'the holder in 0x00C174A0 is a PKCAutoDelete<CBankData>: ??1?$PKCAutoDelete@.. 0x00C17910',
242:'same two arguments in another order: declare ProcessBankEntry as the row does'}
NEWX={51:'??_7?$CSpawnedFunc1@VCQ_BountyHuntScript@NScript@@VCScriptThing@@@@6B@',283:'??_7?$CSpawnedFunc1@VCV_AssassinAttacksScript@NScript@@VCScriptThing@@@@6B@',170:'?SetKnockDown@CTCShotDefinitionBase@NThingShot@@QAEX_N@Z',98:'??1CCombatAction_GenericStrikeResponse@@UAE@XZ',118:None}
Q={int(q[0]):q for q in F}
SHSTATE={}
def shname(nm):
    """state of a SHARED name: (class, rows by state)"""
    if nm in SHSTATE: return SHSTATE[nm]
    k=[r for n,_,r in SH if n==nm]; c=collections.defaultdict(list)
    for a in (k[0] if k else []): c[rowstate(a,nm)[0]].append(a)
    v='none' if not k else 'forB' if set(c)<={'forB','keep'} and c.get('forB') else 'open' if c.get('open') else 'hand' if c.get('hand') else 'forB' if c.get('forB') else 'auto'
    SHSTATE[nm]=(v,c); return SHSTATE[nm]
OV={'008fda24':('hand','??1CAIStateGroup_BuyFromSeller@@UAE@XZ','5 bytes `jmp 0x008FD288` (the implicit destructor); its only caller is the deleting destructor of CAIStateGroup_BuyFromSeller 0x0091A570'),
'004ad960':('hand','??1CBulletTimeManager@@QAE@XZ','the third function of this destructor, on a class whose map is at +0: its callers destroy the manager; ~_Rb_tree and ~map lie elsewhere'),
'004ae760':('hand','??1CScriptConversationManager@@QAE@XZ','the third function of this destructor, on a class whose map is at +0'),
'007bed10':('hand','?IsToDie@CTCShotDefinitionBase@NThingShot@@QBE_NXZ','PDB (both sets); the member at +0x60 is DieOnFrame, the next functions are SetKnockDown 0x007BED30, SetDecapitate 0x007BED40, SetCanBeDeflected 0x007BED50. The PDB says bool, retail returns a whole int: keep the row\'s int body unless a bool spelling gives the bytes'),
'00d9f1a0':('hand','?OnPredicateFail@CMC_Minion@CQ_MinionCampScript@NScript@@EAEXXZ','slot 5 of the table 0x012D6DAC that CMC_Minion::Alloc 0x00D9F0B0 stores; PDB, both sets. The callers\' name belongs to the empty 0x00CDEBD0'),
'00e82940':('hand','?OnPredicateFail@CFisticuffsClubRing@CV_FisticuffsClubScript@NScript@@EAEXXZ','slot 5 of the table 0x012EB02C that CFisticuffsClubRing::Alloc 0x00E82870 stores; PDB, both sets. The callers\' name belongs to the empty 0x00CDEBD0'),
'00476123':('auto','','done at HEAD'),}
def rowstate(a,nm):
    r=rowstate_(a,nm)
    if a in SR and r[0] in('auto','hand') and SR[a][1] and SR[a][1] not in r[2]: r=(r[0],r[1] or (SR[a][0] if a in OV else ''),(r[2]+'; ' if r[2] else '')+(SR[a][1] if r[1]==SR[a][0] else 'research note: '+SR[a][1]))
    return r
def rowstate_(a,nm):
    if a in OV and a not in BLINE and a not in HOT: return OV[a]
    if a in SIM and okp('simple',a): return ('auto',simnew(a),'stores the table of that class')
    s,n,ev=state(a,nm)
    if s=='HOT' or (a in BLINE and s!='keep'): return ('forB',n,ev or 'one of the 185')
    pr=PV.get(('SH2',a)) or PV.get(('DDgen',a)) or PV.get(('D1',a)) or PV.get(('DD',a))
    if s=='patch': return ('auto',(pr[3].split(' ;')[0].strip() if pr and re.match(r'[?_@]',pr[3]) else '') or n or leaf_after(a) or '',ev)
    if s=='rows': return ('auto',n,ev)
    if s=='keep': return ('keep',nm,ev)
    if s=='open': return ('open','',ev)
    if s=='none': return ('forB' if who(a).startswith('B') else 'open','','')
    return ('hand',n,ev)
Bl=lambda r: who(r).startswith('B')
def decide(i):
    q=Q[i]; d=cstate.info(q); a,x,p,rs,k=d['a'],d['x'],d['p'],d['rows'],d['cat']
    if k=='HOT': return ('forB','the 185','','','')
    if k=='alloca': return ('right','right as it is','P','','__alloca_probe and __chkstk are the two names of one library function (toolchain_library); nothing in the sources writes it')
    if k=='E2': return ('hand','static pairs','N','_$E2','')
    if k=='A0': return ('hand','one unit','N','','both names are right: an anonymous-namespace type of one retail object; the two rows must be one unit')
    n=d['nn']
    vis={r for r in rs if r in VIS}
    if a>='012b0000' and vis and k in('table','helperdtor'):
        if vis=={'00c102b0'}: return ('auto','done at HEAD','','','engine/CItemVisitor.h has the visitor classes since NE3_VALIDATE_ITEMS_1')
        return ('auto','libpk visitors','P' if k=='helperdtor' else 'X',p if k=='helperdtor' else x,'the inline destructor stores the base visitor\'s table')
    tabx={'012b44b8':'00c2bcf0','012b44c0':'00c2bd40','012b50e4':'00c363e0','012b51d0':'00c36e00'}
    if a in tabx: return ('auto','libpk visitors','X',x,'closes with the visitor patch of %s'%tabx[a])
    own={'01264214':'00c5d790','012b8fcc':'00c5d790','0129d58c':'00c17b10','012b2dec':'00c17b10','012c2648':'00c331a0','012b4f84':'00c331a0','012354d0':'00550800','01301cd4':'00f36c90','012b2db0':'00c17ad0','012b4e00':'00c31e80'}
    if a in own: return ('auto','class of the table','X' if '__lkvft' in p else 'P',x if '__lkvft' in p else p,'closes with the patch of %s, the only other row that uses the name'%own[a])
    if all(r in LISTS for r in rs) and re.match(r'\?\?1T@@',p): return ('auto','libpk typed lists','P',n or '','each member has its own list class')
    if i in X or i in P:
        w='X' if i in X else 'P'; new=NEWX.get(i) or (x if w=='X' else p)
        if i==556: w,new='P',p
        ev=X.get(i) or P.get(i) or ''
        if i==98: ev='0x00667450 destroys a local CCombatAction_GenericStrikeResponse; the equal function 0x0066A4F0 is the base\'s'
        if i==556: ev='the row 0x0055C300 has the typed name; the static in 0x0121A6D0 is a list<CHoverable*>'
        ed=[a] if w=='X' else rs
        if i in(53,55,68): return ('auto','done at HEAD','X',x,'the row has this name at HEAD (NE/B landing)')
        if all(r in BLINE or Bl(r) for r in ed): return ('forB','calls',w,new,ev)
        return ('hand','calls',w,new,ev)
    if k in('static','unread'):
        c=shname(x)
        if c[0]!='none':
            return (c[0],'names on several rows','','','closes when the other rows of this name have theirs: '+' '.join('%s %d'%(s,len(l)) for s,l in c[1].items()))
        return ('hand','one unit','N','','the name is right on both sides: a file static of one retail object; the rows must be one unit')
    if n and bl(n)==bl(x): return ('auto','names on several rows','X',n,'the row takes the name its callers use')
    todo=[r for r in rs if r not in d['pr']]
    fam='pointer tables' if any(r in cstate.IP for r in rs) else 'base tables' if k=='table' else 'own destructors' if k=='helperdtor' else 'names on several rows'
    if not todo: return ('auto',fam,'P',n or p,'')
    if all(Bl(r) for r in todo): return ('auto' if len(todo)<len(rs) else 'forB',fam,'P',p,'left: B rows '+' '.join(todo))
    return ('hand',fam,'P',n or p,'by hand: '+' '.join(todo))
for i in Q: D[i]=decide(i)
if __name__=='__main__':
    print(collections.Counter(v[0] for v in D.values()),len(D)); print(collections.Counter((v[0],v[1]) for v in D.values()))
    for i,v in D.items():
        if v[0]=='hand' and v[1] not in('static pairs','one unit','calls'): print(i,cat(Q[i]),Q[i][3],v,CA[i][5][:50])
    print(collections.Counter(shname(n)[0] for n,_,_ in SH)); print(collections.Counter(rowstate(a,n)[0] for n,_,r in SH for a in r))

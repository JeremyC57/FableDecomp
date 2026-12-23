"""handback.py -> EDITS.tsv GROUPS.tsv OPEN.tsv FOR_OTHERS.tsv; every one of the 4,322 entries lands in exactly one class (asserted)."""
import sys,subprocess; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *; import final,difflib
from collections import Counter,defaultdict
P=final.plan(); F={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(ME+'/tmp/final.tsv')}
J=[l.rstrip('\n').split('\t') for l in open(ME+'/tmp/join.tsv')]; held={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:] for l in open(ME+'/tmp/held.tsv')}
AUTO={'SCRIPTDTOR','SDLB','SCAFCTOR','DTORADD','MAPCTOR','LSB_VTABLE','SUSPEND_STOP','SUSPEND_DECL','NULLCOORD','NULLCHAR','DELDATA','PARENTDEF','CUTDEF','COUNTER'}
WHAT={'SCRIPTDTOR':'delete the declaration `virtual ~X();` from the local class X (the landed class has an implicit destructor)',
'SDLB':'the same line deleted, plus #define FABLE_RETAIL_CLEVELSCRIPTBASE before the includes','SCAFCTOR':'the scaffold constructor gets a last parameter EmitVftable* (struct EmitVftable; declared in the class), so no copy of the real constructor comes out',
'DTORADD':'add `virtual ~X();` to the local class X (the landed class declares it)','MAPCTOR':'declare `map();` in the local class map',
'LSB_VTABLE':'remove __declspec(novtable) from the local CLevelScriptBase','SUSPEND_STOP':'local SuspendableProcess body lacks `StopRunning = true;`: add it (the copy behaves differently today)',
'SUSPEND_DECL':'local SuspendableProcess body lacks `StopRunning = true;`: declare the function only','NULLCOORD':'global 0x0143E8E0 is the protected static member C3DVector::NullCoord: respell',
'NULLCHAR':'the empty text is the protected static member CCharString::NullChar: respell','DELDATA':'#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (delete of an incomplete class)',
'PARENTDEF':'remove novtable from CParentDefClassBase','CUTDEF':'scaffold constructor with EmitVftable*','COUNTER':'global 0x0143E8F8 is ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A, not g_pGameScriptInterface: respell, cast to GameCalls* at the use',
'W_CLASS':'drop the local class, use engine/<Class>.h','W_NEEDCTOR':'drop the local class, use engine/<Class>.h with the new opt-in FABLE_RETAIL_<CLASS>_CTORS (blocks/)','W_WAVE':'drop the local class, use engine/CArenaWaveDef.h',
'V_CLASSVEC':'real std::vector member from stlport/fable_containers.h, no novtable, no destructor line','V_CLASSVEC2':'as V_CLASSVEC, with fable_string.h, CCountedPointer.h, CScriptThing.h','V_CLASSVEC3':'as V_CLASSVEC2, plus #define FABLE_RETAIL_CLEVELSCRIPTBASE',
'V_ESCORT':'as SDLB, plus ~CCharString() declared in the local CCharString','V_TELEPORT':'TeleportData +0x10 is std::vector<CCharString> itemsCarried, not two CCharStrings; plus SCAFCTOR','V_FIREHEART':'declare virtual ~CFireHeartPatternDef();',
'V_REGIONDEF':'scaffold constructor with EmitVftable*, declare CParentDefClassBase();','V_RELEASE':'ReleaseData sets Data and Info to 0 after the release, as the landed function does','V_SCAFDROP':'delete the scaffold constructor (the row is OnPersist)',
'V_THINGDTOR':'declare virtual ~CScriptThing();','STREQ_MOVE':'operator== belongs to CCharString, move the body from CBasicString','V_NOCASE':'the inline that calls _stricmp is EqualsCaseInsensitive, not operator!=; plus NULLCHAR'}
UND={'00d02b80','00d37530','00dc3fc0','00e1b1f0','00e7e640','00def6a0'}
OLDNEW={'COUNTER':('?g_pGameScriptInterface@@3PAUGameCalls@@A','?pDSTGame@@3PAVCGameScriptInterfaceBase@@A'),'V_NOCASE':('??9CCharString@@QBE_NABV0@@Z','?EqualsCaseInsensitive@CCharString@@QBE_NABV1@@Z')}
own={}; dup=Counter()
for c in final.causes.ORDER:
    for a in P:
        for m in P[a].get(c,[]):
            if F[a][1]=='PASS': own.setdefault((m,a),c)
kls={}; EXTRA={('??4CConversation@@QAEAAV0@ABV0@@Z','00e54d10'):'00e54c50'}
for j in J:
    if j[0].startswith('?push_back@?$vector@VCElement@CDataMarkerOutput') and j[2]=='00cd5170': EXTRA[(j[0],j[2])]='00cdbf10'
for j in J:
    k=(j[0],j[2])
    kls[k]='closed by A' if j[9].startswith('SPAWNBASE') else 'edit' if k in own else 'edit home' if k in EXTRA else 'for others' if j[2] in held and (j[4]!='same' or 'spelling' in j[7]) else 'open' if j[4]!='same' or 'spelling' in j[7] else 'no edit'
assert len(kls)==4322 and len(J)==4322; K=Counter(kls.values()); assert sum(K.values())==4322; print(dict(K))
hm={(j[0],j[2]):j[1] for j in J}
def delta(a):
    o=source(a).split('\n'); n=open(f'{ME}/proven/{a}.cpp').read().split('\n'); r=[];w=[]
    for l in difflib.unified_diff(o,n,n=0,lineterm=''):
        if l.startswith(('---','+++','@@')): continue
        (r if l[0]=='-' else w).append(l[1:].strip().replace('\t',' '))
    f=lambda x:' | '.join(x)[:180]+(' ...' if len(' | '.join(x))>180 else ''); return (f(r) or '-',f(w) or '-')
E=[]; G=defaultdict(lambda:[0,set()]); meth=Counter()
for a in sorted(P):
    if F[a][1]!='PASS': continue
    for c in [c for c in final.causes.ORDER if c in P[a]]:
        ms=[m for m in P[a][c] if own[(m,a)]==c]
        if not ms: continue
        o,n=OLDNEW.get(c) or delta(a); auto=c in AUTO; meth['auto' if auto else 'hand']+=len(ms); G[c][0]+=len(ms); G[c][1].add(a)
        E.append([c,('auto_nodtor' if c=='SCRIPTDTOR' else 'auto_script' if auto else 'hand'),a,o,n,' '.join(sorted({hm[(m,a)] for m in ms})),f'{WHAT[c]}; compiled: own {F[a][3]}, {F[a][4]}; text proven/{a}.cpp, patch in patches/INDEX.tsv',str(len(ms))])
for (m,a),h in EXTRA.items():
    o=('??4CRetailVector_CCharString@@QAEAAU0@ABU0@@Z','??4?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEAAV01@ABV01@@Z') if h=='00e54c50' else ('_M_insert_overflow of vector<CDataMarkerOutput::CElement>, public (@@QAEX)','the same, protected (@@IAEX)')
    E.append(['HOME_NAME','hand',h,*o,h,f'the landed HOME names its callee wrongly, the copy in {a} is right; compiled: own bytes equal, copy equal; text proven/{h}.cpp','1']); meth['hand']+=1; G['HOME_NAME'][0]+=1; G['HOME_NAME'][1].add(h)
for c,r in (('CQ_OakValeBanditRaidScript','00dbf190'),('CQ_TraderConflictEvilScript','00df5c90'),('CV_MazeResearchScript','00ea76e0')):
    E.append(['W_NEEDCTOR','auto_header',f'engine/{c}.h','-',f'blocks/{c}.h',r,f'add-only opt-in; needed by row {r}, counted there','0'])
w=lambda p,h,R:open(f'{ME}/{p}','w').write('\n'.join('\t'.join(x) for x in [h]+R)+'\n')
E.sort(key=lambda e:(-G[e[0]][0],e[0],e[2])); w('EDITS.tsv',['group','method','file_or_row','old','new','retail_address','evidence','closes'],E)
RS1={'SCRIPTDTOR','SDLB','DTORADD','LSB_VTABLE','V_CLASSVEC','V_CLASSVEC2','V_CLASSVEC3','V_ESCORT','V_TELEPORT','W_CLASS','W_NEEDCTOR','SCAFCTOR'}
RISK={'SDLB':'one more pick-any copy per row: ??1?$CLevelScriptBase<...> (5 byte jump), no landed row of that name to compare with','SUSPEND_STOP':'changes behaviour of a copy, towards retail','V_THINGDTOR':'row 00def6a0 of this cause is NOT in the group (OPEN)','HOME_NAME':'0x00CDBDC0 itself is landed under the public spelling: C2 must settle QAEX or IAEX for it first (not compiled)','V_NOCASE':'adds a copy of EqualsCaseInsensitive','W_NEEDCTOR':'three shared headers, add-only'}
FIRST={'SCRIPTDTOR':'tell RS1 first: a shared class made later must not declare the destructor either','W_NEEDCTOR':'the three header blocks','SUSPEND_STOP':'compiled with and without A\'s CSpawnedFuncBase.h line: both hold','SUSPEND_DECL':'compiled with and without A\'s CSpawnedFuncBase.h line: both hold','HOME_NAME':'C2 (spelling of 0x00CDBDC0)'}
R=[]; tot=sum(v[0] for v in G.values()); acc=0; need=tot+K['open']+K['for others']
for i,(c,(n,a)) in enumerate(sorted(G.items(),key=lambda x:(-x[1][0],x[0])),1):
    acc+=n; R.append([str(i),c,str(n),str(len(a)),str(len(a)),RISK.get(c,'low: own function and all other functions unchanged' if c=='SCRIPTDTOR' else 'low'),'RS1 (class declaration)' if c in RS1 else 'C2 (spelling)' if c in('COUNTER','HOME_NAME','NULLCHAR','NULLCOORD','V_NOCASE') else 'none',FIRST.get(c,'-'),f'{acc} of {need} = {100*acc/need:.1f}%'])
w('GROUPS.tsv',['order','group','closes','files_touched','rows_to_recompile','risk','claim_or_overlap','must_come_first','closed_so_far'],R)
WHY={'00f3e120':'row-local STLport and stripifier templates; no edit tried','00f2d6e0':'row-local vector templates; the define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE has no effect on the copy','00d864b0':'local class ScriptThingCopy instead of CScriptThing; replacing it changes the row\'s own function','00e93da0':'constructor calls the base constructor that the landed row expands; behaviour not decided by RS4, not by me either','00e93e40':'constructor calls the base constructor that the landed row expands; behaviour not decided by RS4, not by me either'}
O=[]
for j in J:
    if kls[(j[0],j[2])]!='open': continue
    a=j[2]
    if a in UND: y=(f'declaring the destructor keeps the own function; the copy then calls the destructor (30 bytes) where the landed row expands it: closer, but not equal; text proven/{a}.cpp, patches/undecided/' if j[0].startswith('??_G') else f'gone with the same edit; the row is held back with its other copy'); s='question 1'
    else: y=WHY.get(a,'no edit tried on this copy') if not(a=='00f2d6e0' and not j[0].startswith('?erase')) else 'row-local vector templates; no edit tried on this copy'; s='rewrite of the row on the shared STLport headers, then compile' if a in('00f3e120','00f2d6e0') or a not in WHY else 'another text for the own function' if a=='00d864b0' else 'reading both functions side by side'
    O.append([j[0],j[1],a,j[4],y,s])
w('OPEN.tsv',['function','home','row','behaviour_RS4','reason','what_would_settle_it'],O)
Q=[]
for j in J:
    if kls[(j[0],j[2])]=='for others': Q.append([j[2],held[j[2]][0],f'copy of {j[0]} (home {j[1]}) differs, behaviour {j[4]}: {j[7]}. Held: {held[j[2]][1][:110]}'])
w('FOR_OTHERS.tsv',['row','account','finding'],Q)
print('auto',meth['auto'],'hand',meth['hand'],'rows',len({e[2] for e in E if e[1]!='auto_header'}),'groups',len(R),'open',len(O),Counter(o[2] for o in O),'others',len(Q))
assert meth['auto']+meth['hand']==K['edit']+K['edit home']==sum(int(e[7]) for e in E); assert len(O)==K['open'] and len(Q)==K['for others']

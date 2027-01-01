"""verdicts.py : reading verdicts of ED7 (31 December / 1 January), one line per pair -> TABLE.tsv. Every pair of SCAN.tsv that is not equal/gone must have exactly one verdict."""
import sys,os,csv; sys.argv=sys.argv[:1]; K=os.environ['KEEP']+'/used/'; S=os.environ['S']
V={}
def v(cl,grp,pairs,what,cure):
    for p in pairs.split():
        h,a=p.split(':'); assert (h,a) not in V,p; V[h,a]=(cl,grp,what,cure)
# ---- A : real faults
v('A','A1 type flags','007f5d20:007f5ae0','type test missing: Fable.exe takes only things with ([thing+0x6c]&3)==3 (CThingPhysical); copy takes every thing in the area','define FABLE_RETAIL_CTHINGPHYSICAL_STATTYPEFLAGS')
v('A','A1 type flags','008e3bb0:008dcb60','type test missing: Fable.exe takes only ([thing+0x6c]&0x1f)==0x1f (CThingAICreature); copy takes every thing','define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS and FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_TYPEMASK')
v('A','A1 type flags','007f70d0:007f67c0 007f7340:007f68b0','type test missing: Fable.exe takes only ([thing+0x6c]&0x1f)==0x1f (CThingAICreature); copy takes every thing','define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS')
v('A','A1 type flags','009147e0:00914650','type test missing: Fable.exe takes only ([thing+0x6c]&0xf)==0xf (CThingCreatureBase); copy takes every thing','define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS')
v('A','A1 type flags','0094b490:00947eb0','wrong type test: Fable.exe tests flags 0x807 (CThingObject), copy tests 7 (CThingGameObject): other things pass','define FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS')
v('A','A1 type flags','00959380:00959800','type test missing: Fable.exe takes only flags 0x807 (CThingObject); copy takes every thing','define FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS')
v('A','A1 type flags','009595c0:00959800','type test missing: Fable.exe takes only flags 0x87 (CThingDeadCreature); copy takes every thing','define FABLE_RETAIL_CTHINGDEADCREATURE_STATTYPEFLAGS')
ip='CIntelligentPointer copied as a raw pointer: Fable.exe calls SetPItem 00a01b90 (counts the control block up, releases the old one); copy does not: count too low, block freed while in use'
v('A','A2 owner: intelligent pointer','004aa030:0065574c 0074cfe0:0074d3e0 00788f76:0080e4e0 007698c0:0076a990 00783dd0:00783f00 00788d88:00788f17 00788d88:00788f42',ip,'engine/CIntelligentPointer.h in place of the local class')
v('A','A3 owner: containers copied word by word','00519b80:00507650 00519b80:0051a9d0 00519b80:0051ab90','CRegion::operator=: Fable.exe assigns two vector<long> with vector::operator=; copy copies their three words: both regions own the same block','one CRegion body through a shared header')
v('A','A3 owner: containers copied word by word','0051a900:0051b420 0051a900:0051ba50','CRegion copy constructor: Fable.exe calls the map copy constructor for +0x38; copy copies the two words: both own the same map','one CRegion body through a shared header')
v('A','A3 owner: containers copied word by word','006dbd20:006dccc0 006dbdc0:006dccc0','CAttackHistoryCombo assignment: Fable.exe calls vector::operator=; copy copies the three words: two owners of one block','member as vector in a shared header')
v('A','A3 owner: containers copied word by word','006cb200:006ca850','CEngineTextureMorph assignment: Fable.exe calls vector<CCompositeBlendDesc>::operator= for +8; copy copies three words','member as vector in a shared header')
v('A','A3 owner: containers copied word by word','007dc650:007db2e0','vector<vector<CCard*>> copy: Fable.exe calls vector::operator=; copy copies three words: two owners of one block','stlport vector in place of the local class')
v('A','A3 owner: containers copied word by word','00ad7050:00ad85d0','COptimisedVertex::operator=: Fable.exe calls the tree operator= for +0xa8; copy copies its 12 bytes: two owners of one tree','tree member in the shared header')
v('A','A4 stand-in growth','00a43f20:00a43ff0','resize: Fable.exe calls _M_fill_insert when the vector grows; copy writes the new elements without a new block: writes past the end','stlport/fable_containers.h')
v('A','A4 stand-in growth','0066c3f0:008f4990','_M_insert_overflow: Fable.exe frees the old block; copy never does: leak at each growth','stlport/fable_containers.h')
v('A','A4 stand-in growth','00433530:0044a3b0 00433530:008ed3b0 00436ac0:00947110 004ccce0:004cd400 00743270:00743e60 008ad5f0:008adf90 008f7390:008f71a0','stand-in body: _M_insert_overflow without a new block (no malloc, no free): writes past the end or only moves the end pointer','stlport/fable_containers.h')
v('A','A4 stand-in growth','00412330:005fdad0 00440990:00666b50 00440990:007714b0 00440990:0077a350 00440990:00f37030 00440990:00f372b0 007b6ef0:007b7140','stand-in body: _M_insert_overflow calls an invented function that exists nowhere','stlport/fable_containers.h')
v('A','A4 stand-in growth','0042b4c3:00545b10 005152c0:00a85050','stand-in body: list::_M_insert_dispatch calls an invented function (00545b10) or inserts nothing (00a85050)','stlport/fable_containers.h')
v('A','A4 stand-in growth','009b3630:009b5db0 009b4240:009b6e00 009b54e0:009b7b10','stand-in body: _M_range_insert only appends at the end, without growth and without moving the tail. The own row calls it after reserve at the end, where it is right; for every other caller of this function it is wrong','stlport/fable_containers.h')
v('A','A4 stand-in growth','004c4d50:004c5890 00801ec0:00802190','stand-in body: _Rb_tree::insert_unique with hint (Fable.exe 220 instructions): copy only counts the size up and returns the hint, inserts no node','stlport/fable_containers.h')
v('A','A5 stand-in function','005c3e91:005c66b2 005c47d5:005c8176 005c574e:005c8459 005c5f11:005c9a95 005c66b2:005c8459 005c8176:005c9a95','stand-in body: calls StandInBody, which exists nowhere: the weapon lists of the inventory are not built','callee declared only, no body in the row')
v('A','A5 stand-in function','0042b040:005e4430','GetDef<CThingObjectDef>: copy stores the index itself as the definition pointer and returns true; Fable.exe looks the definition up','GetDef body of the shared definition-manager header')
v('A','A5 stand-in function','00518130:004ff920 007fd110:0095ab50 008ad710:008a86c0 008ad950:008a86c0','stand-in body: rough-area search calls an invented function that exists nowhere','engine/CThingSearchTools.h rough-area bodies with the type flags')
v('A','A5 stand-in function','006fade0:006fb640','CSmallVector<CEvent>::resize: copy never allocates and never shrinks the storage (Fable.exe: new block, constructor loop, free)','shared CSmallVector body or callee declared only')
v('A','A5 stand-in function','00700ae0:00701750','GetOpinions: invented short body (Fable.exe 412 instructions: hero stats, village, faction); copy adds the produced opinions only','callee declared only')
v('A','A5 stand-in function','0074e860:0074ee90','GetRewardItems: copy only sets the gold to 0 and empties the vector (Fable.exe 322 instructions: gold, potions, items)','callee declared only')
v('A','A5 stand-in function','0076cfe0:0076d4f0','CalculateEnemyTC: copy calls two invented functions that exist nowhere','callee declared only')
v('A','A5 stand-in function','00915760:0091e750','GetEvent<CEventChildHurtGoToMother>: copy calls an invented function that exists nowhere','shared GetEvent body')
v('A','A5 stand-in function','00ac8170:00ac8540','PaintSegment: copy sets only the segment number of the first triangle (Fable.exe walks the neighbours through a list)','callee declared only or the body of row 00ac8170')
v('A','A5 stand-in function','00c1b7d0:00c1a370','PKCTRRedblackMap::Remove: copy calls DeleteNode, which exists nowhere (Fable.exe: unlink, DeleteFixup, Release)','shared header body')
v('A','A5 stand-in function','004978a0:00830260','GFFloatRandom: other random generator (0x343fd/0x269ec3, 15 bits) than Fable.exe (0x24a1/0x24df with GFROR13): other random values and another seed sequence','callee declared only')
v('A','A6 destructor','0051ccd0:00506d40','delete of an incomplete class: copy frees only; Fable.exe destroys the connection nodes and frees their block first','include the class before the counted pointer is used')
v('A','A6 destructor','009b0e90:009e2e30 009e2960:009e2e30 009e2970:009e2e30','delete of an incomplete class: copy frees only; Fable.exe calls the virtual destructor','include the class before the counted pointer is used')
v('A','A6 destructor','007a0770:007a4210','~CLightningBeam: the test "item alive -> Kill(true)" is missing: the beam thing stays in the world','shared header body')
v('A','A6 destructor','00519ef0:0051d630','destroys each element with ~CSwitchableBlockage, a name that exists nowhere (Fable.exe: inline list clear)','inline destructor in the shared header')
H='callee exists nowhere, the copy cannot be linked; otherwise the same work as Fable.exe, which has the helper inline: '
v('A','A7 helper without a home','004c0560:004c1060 004c0560:004c10e0',H+'C3DMeshObject::IsAnimated, CTCGraphicAppearance::IsResourcesLoadedForMesh','inline helper in the shared header, or callee declared only')
v('A','A7 helper without a home','005f4c8f:005f519f',H+'CDefinitionManager::GetDef(long,CDefPointer<CExpressionDef>*) as a member without const; GetDef<CDefClassBase> in place of GetDef<CThingBaseDef>; title from a literal in place of the global TITLE_NAME','shared GetDef templates')
v('A','A7 helper without a home','006a8240:00744fb0',H+'CTCNoise::StatGetInterfaceType, CTCNoise::GetDistanceCanBeHeardFrom','inline helper in the shared header')
v('A','A7 helper without a home','00751e80:00752e00',H+'C3DVector::GetAngleXY','inline helper in the shared header')
v('A','A7 helper without a home','007525c0:00752e00',H+'GFIsSignedAngleWithinRange','inline helper in the shared header')
v('A','A7 helper without a home','00761280:00761560',H+'C3DVector::GetAccurateMagnitude, GFTanh (constants 0.5 0.05 5.0 0.25 0.15 equal)','inline helper in the shared header')
v('A','A7 helper without a home','007649d0:00761b50',H+'CIsShapeTrack::operator()','inline helper in the shared header')
v('A','A7 helper without a home','0082cd00:0082cee0',H+'CMinimapData::operator=','member-wise class in the shared header')
v('A','A7 helper without a home','00a3cf20:00a3d3e0',H+'C3DAnimationStateAlpha::operator=','member-wise class in the shared header')
v('A','A7 helper without a home','00a96a90:00a91640',H+'__destroy_aux<C3DVertex2*>','stlport/fable_containers.h')
v('A','A7 helper without a home','008f28a0:008f2280',H+'std::distance, std::advance','stlport/fable_containers.h')
v('A','A7 helper without a home','00ba9360:00ba50a0',H+'CGraphicDataBank::PeekGraphic','inline helper in the shared header')
# ---- N : only a name
N='code equal to Fable.exe; only a name without an address (the copy cannot be linked): '
v('N','N1 global or callee under a wrong name','00b806e0:00b812f0 00b806e0:00b814b0 00b806e0:00b81640',N+'g_pEngineCamera = NEngineInternal::GPCamera 01436ea0','name from the shared header')
v('N','N1 global or callee under a wrong name','00ba9360:00bd3070 00ba95d0:00bd3070 00ba9830:00bd3070 00ba9a70:00bd3070',N+'g_pEnginePrimitiveRenderer = NEngineInternal::GPPrimitiveRenderer 01436e80','name from the shared header')
v('N','N1 global or callee under a wrong name','00ba9360:00ba48f0 00ba95d0:00ba48f0','same work, helpers kept as own functions, SetAsMRU 009fc4a0 in place of its two inline halves; only g_pEnginePrimitiveRenderer has no address (= 01436e80)','name from the shared header')
v('N','N1 global or callee under a wrong name','0048de44:0048e072',N+'g_pGameComponent = CMainGameComponent::PMainGameComponent 013b86a0','name from the shared header')
v('N','N1 global or callee under a wrong name','0052e470:005379f5 0052e4d0:005379f5 0052e4d0:00537776','same work; the four static members carry wrong access letters and names (ScreenWidth/ScreenHeight = DefaultBackBufferWidth/Height)','name from the shared header')
v('N','N1 global or callee under a wrong name','00841de0:00841fc0',N+'basic_string::_M_assign_dispatch as another overload','stlport string header')
v('N','N1 global or callee under a wrong name','00ca7780:00cab370 00ca7780:00cac070',N+'??1CBaseObject = ??1CMyBaseObject 00cacaf0','shared header class')
# ---- B : latent, not used by the row
v('B','B1 not used by the row','0062e900:0087cdf0 0062e900:0087cec0','~CCombatActionBase without its members (pointer, two lists); nothing in the object calls it','shared header class')
v('B','B1 not used by the row','00b93e40:00b94540','~CEngineSceneGrid without the cells; nothing in the object calls it','shared header class')
v('B','B1 not used by the row','00835440:00834530','erase(iterator) hands over to another overload that exists nowhere; nothing in the object calls it','stlport/fable_containers.h')
# ---- C : same behaviour, other form
T_='same search, same type flags, same filter calls; layer table read by byte offset in place of the index'
v('C','C1 rough-area search','00436d60:00435530 00942390:00941fc0 007fcef0:00972990 007fd110:00972830 0063fae0:0063e6f0',T_,'')
v('B','B2 missing null check','00518340:0050a650','Fable.exe tests the thing of the map entry ([entry+4]) for null before it asks for the component; copy does not. The other rough-area searches of Fable.exe read the same field without a test, so a null there is not expected','component form of the rough-area body with the null test')
v('C','C1 rough-area search','005185f0:0050a650 00518900:0050a650 007197c0:00715a70 00746560:00745120 007f9c00:007f9960 008adcc0:008a8010',T_+'; vector growth inline in place of the call','')
v('C','C2 scan flags in one test','00617a90:006001e0 007d4ce0:007d46d0 00910a90:009104d0 009142b0:00913f30 00914330:00913f30 00964230:00964360 009642d0:00964ca0 00964ef0:00964ca0','test 0x21 in place of two tests (bit 0 clear and bit 5 clear); type flags equal','')
S_='standard container code: same elements, same malloc/free/constructor/destructor calls, other inlining'
v('C','C3 container code','00436ac0:00521240 00440590:005813bc 00440590:005bedcb 00440590:005c2118 00440590:005c6b26 00440990:0057e2f1 00454886:007fecb0 00454886:00828710 00454886:00f37660 004649a3:00b21a50 00464ace:00b67ec0 004676ef:00ac2be0 004aa140:006562e7 004aa190:006562e7 004ac940:008ddad0 004ac940:0095ab50 005149f0:0099ba70 005149f0:0099bb80 0051cf10:00507650 0051cf10:00507c30 0051cf10:0051d0a0 0051d0a0:00507650 0051d630:0051d870 006556a8:006566c3 006556a8:006568f2 00655855:006568f2 00655884:006562e7 006a3950:0079d360 006a3950:0079d7e0 0076ada0:00854b90 0076c470:007677e0 0076c590:007677e0 008092d0:00804020 009b4030:009b6e00 009b4e20:009b5db0 009b4eb0:009b7b10 00afe5c0:00afe6f0 00afe5c0:00afe7c0 00f38770:00f37660 00f3b760:00f3f960 00f3f890:00f3e6b0 0042ab73:00ac8540',S_,'')
v('C','C3 container code','00515320:0051d630 0051bcd0:0051d630 0051a810:0051d630 0051c590:0051d630','vector assignment / copy: same elements; the copy always takes a new block where Fable.exe keeps one that is large enough (or calls the copy constructor in place of its inline body)','')
v('C','C3 container code','00835960:00834530 00889ab0:006b6af0 00889b20:006b6af0',S_+'; not used by the row','')
v('C','C4 register or loop form','0074ce40:0074a1e0 0074cee0:0074a1e0 007a3ac0:007a3f30 009200c0:00920480 0095da90:0095ddf0','same instructions except registers, stack slots and jump layout','')
v('C','C4 register or loop form','0057a2d0:0057dc22 005800d6:0057de57 005b26e9:00768210 005f3f7b:005f4c8f 0090e4a0:0090d030 009f65b0:009f6890 00437210:00646762','same calls and values, a helper inline on one side','')
v('C','C4 register or loop form','00caf480:00caf230','~CDeferredCommand: ~CBaseDispatch called in place of its inline body; not used by the row','')
v('C','C5 persistence of a vector','004859ad:00b0d360 004859ad:00b1a870','same five modes; switch as a table, Read3DVector inline','')
v('C?','C6 read by calls and texts only','005eeff2:005f519f','two loops over the three categories where Fable.exe has the body three times; calls and texts come in the same order; fields not compared one by one','')
v('A','A0 missing case','004859ad:0075e4c0','Transfer<C3DVector>: the case MODE_LOAD_BINARY is missing and the default is __assume(0): the jump table holds 0 for mode 2, so reading a binary save jumps to address 0; Fable.exe calls TransferBinaryIn','case added in the row with the traits reader of engine/CPersistTraits.h (tried); better one body through a shared header, as 00b0d360 has it')
RR=[r for r in csv.DictReader(open(K+'SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)]; E={(r['home'],r['row']):r for r in csv.DictReader(open(K+'EMU.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)}
L=[r for r in RR if r['state'] not in('equal','gone')]; k=[(r['home'],r['row']) for r in L]
print('without verdict',sorted(set(k)-set(V)),'verdict without pair',sorted(set(V)-set(k)),'double',len(k)-len(set(k)))
sys.path.insert(0,K); import subprocess
fs=sorted({r['function_RS4'] for r in L}); und=dict(zip(fs,[b.strip().split('\n')[-1] for b in subprocess.run(['llvm-undname'],input='\n'.join(fs)+'\n',capture_output=True,text=True).stdout.strip().split('\n\n')]))
O=[('class','group','home','row','size_fable','size_copy','used','what_differs','cure','reached_by','emulator','function')]
for r in L:
    c,g,w,q=V.get((r['home'],r['row']),('?','','','')); e=E[r['home'],r['row']]
    O.append((c,g,r['home'],r['row'],e['retail_size'],e['copy_size'],r['used_now'],w,q,r['chain'],e['emu']+(' in %s runs'%e['runs'] if e['runs']!='0' else ''),r['function_RS4']))
O[1:]=sorted(O[1:],key=lambda t:({'A':0,'N':1,'B':2,'C?':3,'C':4}.get(t[0],9),t[1],t[2],t[3]))
open(K+'TABLE.tsv','w').write(''.join('\t'.join(x)+'\n' for x in O))
import collections
for c,n in sorted(collections.Counter((t[0],t[1]) for t in O[1:]).items()): print(c[0],c[1],n,'rows',len({t[3] for t in O[1:] if (t[0],t[1])==c}),'functions',len({t[2] for t in O[1:] if (t[0],t[1])==c}))
for c in 'A N B C? C'.split(): print(c,sum(t[0]==c for t in O[1:]),'rows',len({t[3] for t in O[1:] if t[0]==c}),'functions',len({t[2] for t in O[1:] if t[0]==c}))
print('unused',collections.Counter((t[0],t[6]) for t in O[1:]))

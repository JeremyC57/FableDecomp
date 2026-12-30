"""n3.py: comments of the prepared texts (137 rows) against their code, after n2.py; copies the prepared texts fresh"""
from n2 import *
W_=set(open('kits/C_ONE_04.write').read().split()); done=set()
def E0(a):
    if a not in done and a not in W_: E(a); done.add(a)
def L(a,start,new):
    """the comment line that begins with start becomes new ('' = it goes)"""
    E0(a); p=ST+src(a); X=text(p).replace('\r','').split('\n'); I=[i for i,l in enumerate(X) if l.startswith(start)]; assert len(I)==1,(a,start,I); X[I[0]:I[0]+1]=[new] if new else []; open(p,'w',encoding='latin1',newline='').write('\n'.join(X))
def X(a,*subs):
    E0(a); cl(a,*subs)
def cut(a,start,n):
    E0(a); p=ST+src(a); X=text(p).replace('\r','').split('\n'); I=[i for i,l in enumerate(X) if l.startswith(start)]; assert len(I)==1,(a,start,I); X[I[0]:I[0]+n]=[]; open(p,'w',encoding='latin1',newline='').write('\n'.join(X))
R1='// Naming (R1, 2026-12-24)'
L('00c0ddb0','// CString::AppendSigned_','// CString::Append(long value) -- the number in decimal, written into a local buffer, goes to the end of the string'); L('00c0ddb0',R1,'')
L('00c0de00','// CString::AppendSigned_','// CString::Append(unsigned long value) -- the number in decimal, written into a local buffer, goes to the end of the string'); L('00c0de00',R1,'')
N='// Name: descriptive (libpk has no PDB and no RTTI; GameCODA 2.10 SDK searched: no name), '
cut('00c16670','// Name: Forward',7); X('00c16670',('// Leaf: ?PoolAlloc@@YIPAXK@Z\n','// PoolAlloc(unsigned long size) -- memory from the sound library\'s allocator\n// Leaf: ?PoolAlloc@@YIPAXK@Z\n'+N+'the spelling of the caller 0x00C28240.\n'))
cut('00c16680','// Name: Forward',7); X('00c16680',('// Leaf: ?PoolFree@@YIXPAX@Z\n','// PoolFree(void* block) -- gives memory back to the sound library\'s allocator\n// Leaf: ?PoolFree@@YIXPAX@Z\n'+N+'the twin of PoolAlloc 0x00C16670.\n'))
L('00c19610',R1,'')
L('00c1e640','// CPtrArray<CBlendEntry*>::Grow(extra)',''); L('00c1e640',R1,'')
cut('00c2d0f0','// Name: GetInt',8); L('00c2d0f0','// Member getter at','// CClock::GetTime() const -- the time at +0x00'); L('00c2d0f0','// the retail byte offset',N+'the spelling of the callers 0x00C44BD0 and 0x00C46F90, which compare due times with it.')
X('00c3a970',)
L('00c40f50','// _global::AmplitudeToMillibels','// sal_gainToLevel(float gain) -- -10000 mB (silence) for a zero gain; otherwise 2000 * log10(gain) rounded with the FPU\'s current rounding mode and not below -10000')
L('00c61be0',R1,'')
X('00cd237a',('CUnprovenValue4_00cd237a','EScriptActiveStatus'))
cut('00cd283c','// Name: Construct_',7); X('00cd283c',('// Leaf: ??0?$_Rb_tree_base','// std::_Rb_tree_base<std::pair<const CCharString, EScriptActiveStatus>, ..>::_Rb_tree_base(const allocator&) -- takes the header node of the tree (0x18 bytes)\n// Leaf: ??0?$_Rb_tree_base'))
for a,c,n in (('00d34e80','CFireHeartPatternDef','0x34'),('00e54c10','CConversation','0x5c'),('00f27d10','CHeroSoulsWaveDef','0x38'),('00f2d1c0','CFeatDef','0x64')):
    L(a,'// CRetailVector_poly','// std::vector<%s>::_M_clear() -- destroys the elements (%s bytes each) and frees the buffer'%(c,n))
    E0(a); p=ST+src(a); t=text(p).replace('\r',''); i=t.index('// Destructor of a retail std::vector'); j=t.index('One of 19 bodies of this shape.\n')+len('One of 19 bodies of this shape.\n')
    t=t[:i]+'''// Each element's virtual destructor (slot 0, called with 0: its storage stays) runs over [first, last), then the buffer goes to free
// @ 0x00BFEA14 when there is one. One of 19 bodies of this shape.
'''+t[j:]; open(p,'w',encoding='latin1',newline='').write(t)
cut('00d701c0','// Inline-budget:',2)
L('00e32fe0','// CChunkCollectionIndicator::OnPredicateFail','// NScript::CV_ArcheryCompetitionScript::UpdateGameScore()  @ 0x00e32fe0')
L('01224c30','// dynamic initializer for long','// dynamic initializer of _SendMessage @ 0x0143E8C4 = the address of SendMessageA (IAT slot 0x014402F0)')
X('01224c30',('of a static-storage long holding the address','of a function pointer that holds the address'),('so not folded. The stored global is named by address.','so not folded. Name: ImeUi.cpp of the DirectX SDK.'))
L('01224c40','// dynamic initializer for long','// dynamic initializer of g_pszIndicatior @ 0x0143E8C0 = g_aszIndicator[0]')
X('01224c40',('of a static-storage long computed from another global','of a pointer read from another global'),('so not folded). Both objects are named by address.','so not folded). Names, with this spelling: ImeUi.cpp of the DirectX SDK.'))
X('00e75ba0',('ends in the landed DeclareGossipCategories 0x00E76040 (the mayor gossip categories; landed under the\n//   propagated CGameflowScript label)','ends in GossipSetup 0x00E76040 (the mayor gossip categories)'),('DeclareGossipCategories 0x00E76040','GossipSetup 0x00E76040'))
for a in open('w/oldrows').read().split(): E0(a)

# dt6b.py: C_DEFTAB_6, the renamed homes: thin rows for the deleting destructors and the wrapper slots, three member functions on the shared headers, their tests, names.txt, rows.txt, NEW
import glob,os,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_coord/'; D=S+'lanes/CB4/in/C_DEFTAB_6/'
def src(a): return glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
names={}
def thin(a,sym,unit,lines):
    p=src(unit); inc='../'+p[len(W+'rebuild/'):]
    open(D+'src/%s.cpp'%a,'w').write('\n'.join([lines[0],'// Leaf: '+sym]+lines[1:]+['#include "%s"'%inc])+'\n'); names[a]=sym
G=[('004eb8a1','CMultiStaticMeshEntryDef','004eb864','Ego_d.pdb has it; FableWin.pdb has the ??_E form.'),('004eac59','CPrizeScoreDef','004eac30','FableWin.pdb 0x01C2E8EC has it.'),('004eafa7','CShoveHaPennyRegionDef','004eaf7e','Ego_d.pdb has it.'),('004d8427','CShopItemDef','004e9c39','Ego_d.pdb has it.'),('004ebe96','CCardPositionsDef','004ebdf1','FableWin.pdb 0x01C2EAE6 has it.')]
for a,c,u,n in G:
    thin(a,'??_G%s@@UAEPAXI@Z'%c,u,['// %s::`scalar deleting destructor\'(unsigned int) -- slot 0 of the class table of %s: end the object, then free it when flag bit 0 is set'%(c,c),'// Name: written by the compiler; '+n,'// TU: VC7.1 writes it beside the class table, in the unit of 0x%s, included below with no code of its own (Option S).'%u.upper()])
thin('0046642a','??_GCDialogueLayerDef@NSpeechGainManager@@UAEPAXI@Z','004663e7',["// NSpeechGainManager::CDialogueLayerDef::`scalar deleting destructor'(unsigned int) -- slot 0 of its class table: end the object, then free it when flag bit 0 is set",'// Name: written by the compiler; FableWin.pdb 0x01A0A8EB has it. The landed name was that of another class, CLandscapeBackgroundPatch.','// TU: VC7.1 writes it beside the class table, in the unit of 0x004663E7, included below with no code of its own (Option S).'])
thin('00f25cb0','??_GCArenaWaveDef@@UAEPAXI@Z','00f28550',['// CArenaWaveDef::`scalar deleting destructor\'(unsigned int) -- slot 0 of the class table 0x012FB2F0: end the object, then free it when flag bit 0 is set','// Name: written by the compiler; Ego_r.pdb 0x00CFAAE0 has it, FableWin.pdb 0x03B5C6E0 has the ??_E form. The landed name was made from the address.','// TU: VC7.1 writes it beside the class table, in the unit of 0x00F28550, included below with no code of its own (Option S).'])
U={'CArenaWaveDef':'00f28550','CHeroSoulsWaveDef':'00f28d90','CArenaRoundDef':'00f35170','CHeroSoulsRoundDef':'00f35970'}
T={'Size':'the element count of the wrapped vector','AreDefaultValsApplied':'the flag DefaultValsApplied of one element','SetDefaultValsApplied':'set the flag DefaultValsApplied of one element','Transfer':'hand the context to the virtual Transfer of one element'}
SL={'Size':0,'AreDefaultValsApplied':2,'SetDefaultValsApplied':3,'Transfer':4}
for l in open(S+'lanes/CB4/r/d6slots.txt'):
    a,s=l.rstrip('\n').split('\t'); m=re.match(r'\?(\w+)@\?\$CPersistContext_TransferableVectorOfSubComponents@V(\w+)@@@@',s); f,c=m.groups()
    if c not in U: continue
    n=s.replace('@@@@UAE','@@@@EAE'); assert n!=s
    thin(a,n,U[c],['// CPersistContext_TransferableVectorOfSubComponents<%s>::%s -- slot %d of the wrapper\'s class table: %s'%(c,f,SL[f],T[f]),'// Name: private virtual in Ego_r.pdb and FableWin.pdb; the landed name had it public.','// TU: a member of a class template; VC7.1 writes it beside the class table, in the unit of 0x%s, included below with no code of its own (Option S).'%U[c].upper()])
def w(a,sym,t): open(D+'src/%s.cpp'%a,'w').write(t); names[a]=sym
w('004eac7b','?Transfer@CPrizeScoreDef@@UAEXAAVCPersistContext@@@Z','''// CPrizeScoreDef::Transfer(CPersistContext&) -- persist the two members: Score, then Mult
// Leaf: ?Transfer@CPrizeScoreDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EAC7B, thiscall, `ret 4`; slot 18 of the class table 0x012437D4. Name: Ego_r.pdb 0x004FBEFE, FableWin.pdb 0x01C2E8AD.
// Callees: CPersistContext::Transfer<float> 0x00431061, CPersistContext::Transfer<long> 0x00431102.
#define FABLE_RETAIL_DEF_CLASS_BASE
#pragma optimize("s", on)
#include "engine/CPrizeScoreDef.h"
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};
void CPrizeScoreDef::Transfer(CPersistContext& context)
{
    context.Transfer(Score);
    context.Transfer(Mult);
}
''')
w('004e069f','?Copy@CShopItemDef@@UAEXPBVCDefClassBase@@@Z','''// CShopItemDef::Copy(const CDefClassBase*) -- assign from a definition of the same class: the base part out of line, then Type and the shop item
// Leaf: ?Copy@CShopItemDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E069F, 36 bytes, thiscall, `ret 4`; slot 19 of its class table. Name: Ego_r.pdb 0x004FA000, FableWin.pdb 0x01BA72A4.
// Callee: CDefClassBase::operator= 0x00431F10.
// Shape: the compiler's own assignment, expanded; the CShopItem goes as one block of 28 bytes (`push 7 ; pop ecx ; rep movsd`), /Os.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CSHOPITEMDEF_ASSIGN_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CShopItemDef.h"
void CShopItemDef::Copy(const CDefClassBase* source)
{
    *this = *static_cast<const CShopItemDef*>(source);
}
''')
w('00466426','?GetSizeofClass@CDialogueLayerDef@NSpeechGainManager@@UAEKXZ','''// NSpeechGainManager::CDialogueLayerDef::GetSizeofClass() -- the size of the class, 64 bytes
// Leaf: ?GetSizeofClass@CDialogueLayerDef@NSpeechGainManager@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00466426; slot 20 of its class table. Name: Ego_r.pdb 0x00473048, FableWin.pdb 0x01A0A7F3.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NSpeechGainManager_CDialogueLayerDef.h"
unsigned long NSpeechGainManager::CDialogueLayerDef::GetSizeofClass()
{
    return sizeof(*this);
}
''')
w('004d405a','??0CShopItemDef@@QAE@XZ','''// CShopItemDef::CShopItemDef() -- the base constructor out of line, the class table, the CShopItem member at +0x2c out of line, Type cleared
// Leaf: ??0CShopItemDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D405A, 30 bytes, thiscall, plain `ret`; class table 0x0123B644 (RTTI .?AVCShopItemDef@@ : CSubDefClassBase).
// Callees: CSubDefClassBase::CSubDefClassBase 0x0044C0C0, CShopItem::CShopItem 0x004D4033.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#include "fable_compiler.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CShopItemDef.h"
CShopItemDef::CShopItemDef()
{
    Type = 0;
}
''')
UI={'00431be0':'??0CUIIconsDef@NUISystem@@QAE@XZ','00431dd0':'??_GCUIIconsDef@NUISystem@@UAEPAXI@Z','00432e00':'?Alloc@CUIIconsDef@NUISystem@@SIPAVCDefClassBase@@XZ','006301a0':'??1CUIDef@NUISystem@@UAE@XZ'}
OUT={'00455f3c','00455fa0','00455fa8','00455fb4'}   # engine/CPersistContext.h: small kit of its own
self={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv') if '\t' in l}
for a in sorted(x[:-4] for x in os.listdir(D+'src')):
    if a in OUT or a in names: continue
    t=open(D+'src/%s.cpp'%a).read(); m=re.search(r'^// Leaf: (\?\S.*)$',t,re.M); names[a]=UI.get(a) or (m.group(1) if m and '@@' in m.group(1) else None) or self.get(a,'??')
open(D+'names.txt','w').write(''.join('%s=%s\n'%x for x in sorted(names.items()))); open(D+'rows.txt','w').write(''.join(a+'\n' for a in sorted(names)))
print(len(names)); print('\n'.join('%s %s'%(a,n) for a,n in sorted(names.items()) if '@@' not in n or a[:4] in('004e','0046','007d','00f2')))

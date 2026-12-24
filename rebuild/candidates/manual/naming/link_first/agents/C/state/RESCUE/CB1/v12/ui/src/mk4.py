import os,subprocess,re
W=os.environ['W']; D=os.environ['L']+'/v12/ui/src/'
HD='''#define FABLE_RETAIL_CTEXT_OVERRIDES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CTEXT_LAYOUT
#include "engine/CText.h"
'''
def out(a,t): open(D+a+'.cpp','w').write(t)
out('0054ff30','''// NUISystem::CText::GetSize() const -- returns the component's Size
// Leaf: ?GetSize@CText@NUISystem@@UBE?AVC2DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054FF30, thiscall, `ret 4` (the result goes through the hidden pointer).
// Identity: slot 23 of the NUISystem::CText vtable 0x01249CCC, and in no other table; slot 23 is GetSize in the CComponent table. FableWin.pdb spells the function as above.
//   It copies the two words at +0xCC (CComponent::Size, engine/NUISystem_CComponent.h).
'''+HD+'''namespace NUISystem {
C2DVector CText::GetSize() const
{
    return Size;
}
}
''')
for a,n,s in (('0054ff70','MakeUnavailable',92),('0054ff80','MakeUnavailableDynamically',93)):
    out(a,'''// NUISystem::CText::%s() -- sets Unavailable
// Leaf: ?%s@CText@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 8 bytes: `mov byte ptr [ecx+189h],1 ; ret`.
// Identity: slot %d of the NUISystem::CText vtable 0x01249CCC, and in no other table; %s spells the function as above. +0x189 is CText::Unavailable, which
//   MakeAvailable 0x0054FF90 clears.
'''%(n,n,a.upper(),s,'Ego_r.pdb and FableWin.pdb' if s==93 else 'FableWin.pdb')+HD+'''namespace NUISystem {
void CText::%s()
{
    Unavailable = true;
}
}
'''%n)
f=subprocess.run(['git','ls-files','rebuild/src/compiled/*0054ecb0.cpp'],cwd=W,capture_output=True,text=True).stdout.strip(); s=open(W+'/'+f,encoding='latin-1').read().replace('\r\n','\n')
h=s[:s.index('class C2DVector { public:')].replace('// Leaf: CanScroll\n','// Leaf: ?CanScroll@CText@NUISystem@@UAEM_NAAVC2DBoxF@@@Z\n')
h=re.sub(r'// Callees: own slot 135.*?\n//          NUISystem::CManager::GetUIScale','// Callees: GetState (slot 135, +0x21C) with TargetState, NUISystem::CManager::GetInstance 0x0041E5F2 (`__fastcall`),\n//          NUISystem::CManager::GetUIScale',h,flags=re.S)
b=s[s.index('float NUISystem::CText::CanScroll'):]
out('0054ecb0',h+HD+'#include "engine/NUISystem_CManager.h"\n'+b)
p=D+'0054ecb0.cpp'; s=open(p).read()
for o,n in (('after the slot-135 refresh, reports','after GetState(TargetState), reports'),('own slot 112 (+0x1C0) GetPosition\n//          (C2DVector by hidden pointer)','own slot 112 (+0x1C0)\n//          GetTargetRenderPosition (C2DVector by hidden pointer)'),
 ('shared by GetUIScale and GetPosition (one','shared by GetUIScale and GetTargetRenderPosition (one'),('//        return re-calls GetPosition (no CSE','//        return re-calls GetTargetRenderPosition (no CSE'),
 ('// Layout: retail CDraggableInto 0x15C (PDB minus 0x30): the height word at +0xD0 and the pointer at +0x148 are named\n//         descriptively (engine/CText.h pads them).\n','// Layout: Size.Y at +0xD0 (CComponent) and TargetState at +0x148 (CChangingStateComponent), both as in the shared headers.\n// Identity: slot 88 of the NUISystem::CText vtable 0x01249CCC, and in no other table; Ego_r.pdb and FableWin.pdb spell it as in the Leaf line.\n'),
 ('#include "engine/NUISystem_CManager.h"\n','#define FABLE_RETAIL_CMANAGER\n#include "engine/NUISystem_CManager.h"\n'),('const C2DBoxF& bounds)\n{\n    vslot135(m_pScrollContext);','C2DBoxF& bounds)\n{\n    GetState(TargetState);'),
 ('CText::CanScroll(bool down, const C2DBoxF& bounds) --','CText::CanScroll(bool down, C2DBoxF& bounds) --'),('extent.Y = m_textHeight;','extent.Y = Size.Y;')):
    assert s.count(o)==1,o; s=s.replace(o,n)
i=s.index('float NUISystem::CText::CanScroll'); s=s[:i]+s[i:].replace(' GetPosition()',' GetTargetRenderPosition()').replace('(GetPosition()','(GetTargetRenderPosition()'); open(p,'w').write(s)

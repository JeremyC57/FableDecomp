# n8.py : C's answers of 30 Dec 09:36. Runs at the end of n6.py, after n7.py
import glob
_p=[x for x in glob.glob(W+'rebuild/src/compiled/00/c3/*_00c3d090.cpp')]; _t=open(_p[0],encoding='latin1',newline='').read().replace('\r','')
assert _t.count('extern long g_lastError_0143bb48;                  // 0x0143BB48')==1
_t=_t.replace('extern long g_lastError_0143bb48;                  // 0x0143BB48','extern int CODA_Error;                             // 0x0143BB48, GameCODA SDK')
_t=_t.replace('    if (g_lastError_0143bb48 == 0) {\n        g_lastError_0143bb48 = code;','    if (CODA_Error == 0) {\n        CODA_Error = code;'); assert 'g_lastError_0143bb48 =' not in _t
whole('00c3d090',_t)
_s=text(ST+src('00cd3604')).replace('\r',''); _i=_s.index('namespace std {'); _n='pair<CCharString const, CScriptGameResourceObjectScriptedThingBase>'
whole('00cd3604',_s[:_i]+'''namespace std {
typedef %s CNodeValue;
typedef _Rb_tree<CCharString, CNodeValue, _Select1st<CNodeValue>, less<CCharString>, allocator<CNodeValue> > CNodeTree;
// malloc and the copy constructor called directly, as Fable.exe does: STLport's body through allocate() writes a copy of allocate that differs from 0x00E9A270.
template <>
CNodeTree::_Link_type CNodeTree::_M_create_node(const CNodeValue& value)
{
    _Link_type node = (_Link_type)malloc(sizeof(_Rb_tree_node<CNodeValue>));
    new (&node->_M_value_field) CNodeValue(value);
    return node;
}
template CNodeTree::_Link_type CNodeTree::_M_create_node(const CNodeValue&);
}
'''%_n)
_s=text(ST+src('00d701c0')).replace('\r',''); _s,_n=re.subn(r'// Fidelity: scaffolding[^\n]*\nnamespace \{\n[^\n]*MakePredicate[^\n]*\n\}\n','',_s); assert _n==1
_a='// Fidelity: scaffolding, not retail. In Fable.exe\'s object other scripts used the handle before this Main; here this helper does.\n'; assert _s.count(_a)==1
whole('00d701c0',_s.replace(_a,_a[:-1]+' Without it the compiler\n//   expands the handle\'s destructor in Main (it calls ~CCountedPointer and ~CBaseObject); Fable.exe calls the destructor 0x007E74D0.\n'))
_s=text(ST+src('00cff9a0')).replace('\r',''); _a='    FABLE_FORCEINLINE void clear() { _M_t.clear(); }'; assert _s.count(_a)==1 and 'Inline-budget' not in _s
whole('00cff9a0',_s.replace(_a,'    // Inline-budget: forceinline -- Fable.exe calls _Rb_tree::clear 0x00CD3699 directly at the clear() of this map.\n'+_a))
_s=text(ST+src('00c40f50')).replace('\r',''); _i=_s.index('#include "libpk/FtoL.h"')
whole('00c40f50',_s[:_i]+'''#include "engine/SalMath.h"

// Fidelity: scaffolding, not retail. sal_gainToLevel is a static function of the SDK's SalMath.h; this helper takes its address, so that the compiler writes it.
namespace {
int (__cdecl* GainToLevelAddress())(float) { return &sal_gainToLevel; }
}
''')

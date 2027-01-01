"""l4.py : the texts of C_ONE_LEFT4 -> $L/w/L4/rebuild, read from HEAD (repeatable)"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
st=L7+'w/L4/'; done=[]
def rt(p): return subprocess.run(['git','show','HEAD:'+p],cwd=W,capture_output=True).stdout.decode('latin1')
def wr(p,t): q=st+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)
def one(t,a,b): assert t.count(a)==1,(a[:60],t.count(a)); return t.replace(a,b)
def src(a,f): s='rebuild/src/compiled/'+C()[a]['Source']; t=rt(s); wr(s,f(t)); done.append(a)
def tst(a,f): s='rebuild/tests/'+C()[a]['TestSource']; wr(s,f(rt(s)))
def cut(t): return t[:t.index('#include "fable_compiler.h"')]
SH='''//   plain `inline` (a 19-byte forwarder, graded), so it is `__forceinline` here.
'''
def m(t):
    t=one(cut(t),SH,'''//   plain `inline` (a 19-byte forwarder, graded); stlport/fable_map.h forces it (FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY).
// Pick-any copies: map<unsigned long, long>'s other tree members are size code in Fable.exe (0x0045106F, 0x004507A1, 0x00451046, 0x004518E1);
//   FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER with _CTORS_SIZE_ONE compiles this object's copies of them so.
''')
    return t+'''#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_CTORS_SIZE_ONE
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY
#define FABLE_RETAIL_STLP_MAP_COPY_CTOR_BODY
#include "stlport/fable_map.h"

template std::map<unsigned long, long>::map(const std::map<unsigned long, long>&);
'''
src('00a96e40',m)
src('00ad3a10',lambda t: one(cut(t),SH,SH.replace('so it is `__forceinline` here','so stlport/fable_map.h forces it (FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY)').replace('graded),','graded),'))+'''#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY
#define FABLE_RETAIL_STLP_SET_COPY                                       // the declaration; its one body is below
#include "stlport/fable_map.h"

namespace std {
template <class K, class Compare, class A> set<K, Compare, A>::set(const set<K, Compare, A>& x) : _M_t(x._M_t) { }   // STLport 4.6 _set.h
}
template std::set<unsigned long>::set(const std::set<unsigned long>&);
''')
src('006d4d00',lambda t:'''// CIntelligentPointer<CThingAICreature>::Get() const -- the item as its own type: CBaseIntelligentPointer::GetPItem with a cast that changes nothing
// Leaf: ?Get@?$CIntelligentPointer@VCThingAICreature@@@@QBEPAVCThingAICreature@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D4D00, 5 bytes: `jmp 0x00A01B50` (the tail call of GetPItem). Nothing calls it: the free-standing copy of an inline member.
// Class (proven): the function stands in tc_followed.obj between IS_THING_DEAD<CThingBuilding*> 0x006D4CE0 and the copy constructor 0x006D4D10 of
//   CIntelligentPointer<CThingAICreature> (RTTI of its table 0x0123E7E0). CTCFollowed holds lists of CIntelligentPointer<CThing> and
//   CIntelligentPointer<CThingAICreature> only, and CThing's two copies of this jump stand at 0x004A97C0 and 0x004A97D0.
// Member (best evidence): ?Get@, ??C (operator->) and the private ?GetPointer@ of this class are all in the PDBs and all compile to this one jump; Ego_r.pdb
//   has no free-standing copy of any of them, so the choice of Get is not proven.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
class CThingAICreature;
#include "engine/CIntelligentPointer.h"

template CThingAICreature* CIntelligentPointer<CThingAICreature>::Get() const;
''')
src('00c2d0c0',lambda t:'''// CAtmosLimits::CAtmosLimits(long first, long second) -- stores the two counters
// Leaf: ??0CAtmosLimits@@QAE@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D0C0, 18 bytes, thiscall, `ret 8`, returns this.
// Identity: a constructor. Its only caller, the constructor of the atmosphere system 0x00C14E40, builds the member at +0x70 with (0, limit); the first counter is the one that
//   0x00C14DD0 counts up at every step of the system.
// Name: descriptive. libpk is in no PDB name set and has no RTTI; libpk/CSoundAtmos.h declares the class.
#include "libpk/CSoundAtmos.h"

CAtmosLimits::CAtmosLimits(long first, long second) : m_first(first), m_second(second) { }
''')
src('00a0ccd0',lambda t: one(one(t,'// Leaf: ?ReadAsStringUntilCharacter@CWStringParser@@QAE?AVCWideString@@_W@Z','// Leaf: ?ReadAsStringUntilCharacter@CWStringParser@@QAE?AVCWideString@@G@Z'),
 '98 bytes (+int3). PDB ?ReadAsStringUntilCharacter@CWStringParser@@QAE?AVCWideString@@_W@Z','98 bytes (+int3). PDB ?ReadAsStringUntilCharacter@CWStringParser@@QAE?AVCWideString@@_W@Z (`_W` = native wchar_t; here wchar_t is unsigned short, `G`, as in the callers)'))
# ---- tests, all on the rows' own objects
STL='''namespace std {
template <class T> struct less { };
template <class T> class allocator { };
template <class A, class B> struct pair { A first; B second; };
template <class T> struct _Identity { };
template <class P> struct _Select1st { };
template <class V> struct _Rb_tree_node { bool color; _Rb_tree_node* parent; _Rb_tree_node* left; _Rb_tree_node* right; V value; };
template <class K, class V, class KoV, class C, class A> class _Rb_tree {
public:
    _Rb_tree_node<V>* header; unsigned int count;
private:
    _Rb_tree_node<V>* _M_copy(_Rb_tree_node<V>* x, _Rb_tree_node<V>* p);          // the row calls it; defined below
};
%s
}
'''
def copytest(a,cls,decl,val,tree,key,what):
    return lambda t:'''// Behaviour test of 0x%s, the copy constructor of std::%s, run on the row's own object.
// The object calls malloc and the tree's _M_copy; the test defines _M_copy (it clones the nodes and records its two arguments) and checks the new header: its
// colour, the copied root under it, the first and the last node, the count. An empty source gives root 0 and a header that points to itself.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
'''%(a.upper(),what)+STL%decl+'''typedef %s Value;
typedef std::_Rb_tree_node<Value> Node;
typedef %s Tree;
typedef %s Container;

static int g_copies, g_clones, g_fail; static Node* g_from; static Node* g_under;
static void Check(bool ok, const char* what) { if (!ok) { ++g_fail; printf("FAIL %%s\\n", what); } }
static Node* Clone(Node* x, Node* parent)
{
    if (!x) return 0;
    Node* n = (Node*)malloc(sizeof(Node)); memcpy(n, x, sizeof(Node)); ++g_clones;
    n->parent = parent; n->left = Clone(x->left, n); n->right = Clone(x->right, n); return n;
}
template <> Node* Tree::_M_copy(Node* x, Node* p) { ++g_copies; g_from = x; g_under = p; return Clone(x, p); }

static Node* Make(long key, Node* l, Node* r)
{
    Node* n = (Node*)calloc(1, sizeof(Node)); n->color = true; %s; n->left = l; n->right = r;
    if (l) l->parent = n; if (r) r->parent = n; return n;
}
static void Case(Node* root, unsigned int count, long first, long last)
{
    Node* h = (Node*)calloc(1, sizeof(Node)); h->parent = root; h->left = h->right = (Node*)0x5A5A5A5A; if (root) root->parent = h;
    union { double align; char raw[sizeof(Tree) + 16]; } from, to; memset(&from, 0xC5, sizeof from); memset(&to, 0xC5, sizeof to);
    Tree& s = *(Tree*)from.raw; Tree& d = *(Tree*)to.raw; s.header = h; s.count = count; g_copies = g_clones = 0; g_from = g_under = 0;
    Container* (__fastcall *none)(void) = 0; (void)none;
    new (to.raw) Container(*(const Container*)from.raw);
    Check(d.header != h && d.count == count, "own header, the same count");
    Check(d.header->color == false, "the header is red");
    Check(s.header == h && s.count == count && h->parent == root, "the source is unchanged");
    Check((unsigned char)to.raw[12] == 0xC5 || sizeof(Tree) > 8, "nothing behind the object");
    if (!root) { Check(g_copies == 0 && d.header->parent == 0 && d.header->left == d.header && d.header->right == d.header, "empty source"); return; }
    Check(g_copies == 1 && g_from == root && g_under == d.header, "_M_copy(root of the source, new header)");
    Check(d.header->parent && d.header->parent != root && d.header->parent->parent == d.header, "root under the new header");
    Check(d.header->left->%s == (unsigned long)first && d.header->right->%s == (unsigned long)last, "first and last node");
    Check(d.header->left != root && d.header->right != root || count == 1, "the nodes are the copies");
}
int main()
{
    Case(0, 0, 0, 0);
    Case(Make(7, 0, 0), 1, 7, 7);
    Case(Make(50, Make(20, Make(10, 0, 0), Make(30, 0, 0)), Make(80, 0, Make(90, 0, 0))), 6, 10, 90);
    Case(Make(5, 0, Make(6, 0, Make(8, Make(7, 0, 0), 0))), 4, 5, 8);
    Case(Make(9, Make(3, 0, Make(4, 0, 0)), 0), 3, 3, 9);
    printf(g_fail ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n"); return g_fail != 0;
}
'''%(val,tree,cls,key[0],key[1],key[1],a,a)
MAP='template <class K, class T, class C = less<K>, class A = allocator<pair<const K, T> > > class map {\npublic:\n    map(const map& x);                                                            // the row\n    _Rb_tree<K, pair<const K, T>, _Select1st<pair<const K, T> >, C, A> tree;\n};'
SET='template <class K, class C = less<K>, class A = allocator<K> > class set {\npublic:\n    set(const set& x);                                                            // the row\n    _Rb_tree<K, K, _Identity<K>, C, A> tree;\n};'
V='std::pair<const unsigned long, long>'
NEW=lambda f:(lambda t: f(t).replace('#include <string.h>\n','#include <string.h>\n#include <new>\n').replace('    Container* (__fastcall *none)(void) = 0; (void)none;\n',''))
tst('00a96e40',NEW(copytest('00a96e40','std::map<unsigned long, long>',MAP,V,'std::_Rb_tree<unsigned long, Value, std::_Select1st<Value>, std::less<unsigned long>, std::allocator<Value> >',('*(long*)&n->value.first = key; n->value.second = -key','value.first'),'map<unsigned long, long>')))
tst('00ad3a10',NEW(copytest('00ad3a10','std::set<unsigned long>',SET,'unsigned long','std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> >',('n->value = key','value'),'set<unsigned long>')))
tst('006d4d00',lambda t:'''// Behaviour test of 0x006D4D00 CIntelligentPointer<CThingAICreature>::Get, run on the row's own object: it returns what GetPItem of the same pointer returns.
// The object calls CBaseIntelligentPointer::GetPItem; the test defines it and records the object it is called on.
#include <stdio.h>
class CBaseObject { public: int Id; };
class CThingAICreature;
class CBaseIntelligentPointer { public: void* Table; CBaseObject* Item; CBaseObject* GetPItem() const; };
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: T* Get() const; };
static const void* g_on; static int g_calls;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { g_on = this; ++g_calls; return Item; }
int main()
{
    CBaseObject a, b; CIntelligentPointer<CThingAICreature> p[2]; p[0].Table = p[1].Table = 0; p[0].Item = &a; p[1].Item = &b;
    bool ok = (void*)p[0].Get() == &a && g_on == &p[0] && (void*)p[1].Get() == &b && g_on == &p[1];
    p[0].Item = 0; ok = ok && p[0].Get() == 0 && g_on == &p[0] && g_calls == 3 && p[1].Item == &b;
    printf(ok ? "006d4d00_TEST PASS\\n" : "006d4d00_TEST FAIL\\n"); return !ok;
}
''')
tst('00c2d0c0',lambda t:'''// Behaviour test of 0x00C2D0C0 CAtmosLimits::CAtmosLimits, run on the row's own object: the two values are stored in order, nothing behind them is written.
#include <stdio.h>
#include <new>
struct CAtmosLimits { CAtmosLimits(long first, long second); long m_first, m_second; };
int main()
{
    long raw[4] = { 0x11111111, 0x22222222, 0x33333333, 0x44444444 };
    CAtmosLimits* p = new (raw + 1) CAtmosLimits(0, 7);
    bool ok = (void*)p == raw + 1 && raw[0] == 0x11111111 && raw[1] == 0 && raw[2] == 7 && raw[3] == 0x44444444;
    new (raw) CAtmosLimits(-5, 0x12345678); ok = ok && raw[0] == -5 && raw[1] == 0x12345678 && raw[2] == 7;
    printf(ok ? "PASS_00c2d0c0\\n" : "FAIL_00c2d0c0\\n"); return !ok;
}
''')
# ---- LHA::CEventPlayOptions: the four names of the type records (Ego_r, Ego_d, FableWin: method list, order, parameter types)
REN=[('SetLoopCount','OverrideLoopCount'),('SetInterruptable','OverrideInterruptable'),('SetFlag16','OverrideGainFaderSend'),('SetFlag','OverridePitchFaderSend')]
def ren(t):
    for a,b in REN: t=re.sub(r'\b%s\b'%a,b,t)
    return t
p='rebuild/include/engine/LHA_CEventPlayOptions.h'; t=rt(p)
i=t.index(' void SetFlag16('); j=t.index('#endif\n#ifdef FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS')
t=t[:i]+""" // Names and parameter types: type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb (the class's method list; no PDB has a symbol for them).
 void OverrideGainFaderSend(unsigned int index,bool set);  // 0x00C0A8A0 (WhichGainSendFaders +0x2a / Params.GainSendFaders +0x4c)
 void OverridePitchFaderSend(unsigned int index,bool set); // 0x00C0A8C0 (WhichPitchSendFaders +0x2c / Params.PitchSendFaders +0x4e)
"""+t[j:]
i=t.index(' // Opt-in (hand3c2'); j=t.index('#endif\n};')
t=t[:i]+""" // Opt-in (row 0x00AABF60 CSoundEmitterLH::PlaySample): two of the out-of-line parameter setters; each stores one member of Params and sets its bit
 // in WhichParams. Names and parameter types as above. Declarations only.
 void OverrideLoopCount(int loopCount);                    // 0x00C0A860 (bit 0x20, Params.LoopCount +0x48)
 void OverrideInterruptable(bool interruptable);           // 0x00C0A880 (bit 0x80, Params.Interruptable +0x54)
"""+t[j:]; wr(p,t)
NM='// Name (proven): the method list of LHA::CEventPlayOptions in the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb; its order is the order of the functions\n//   here (0x00C0A800..0x00C0A8C0), and parameter types, bits and members agree. No PDB has a symbol for it.'
for a in('00c0a860','00c0a880'):
    def f(t):
        t=re.sub(r'^// Name: descriptive[^\n]*',NM,ren(t),flags=re.M); return t
    src(a,f)
def g(what,bits,w1,w2,helper,prm):
    def f(t):
        t=ren(t); i=t.index('#define FABLE_RETAIL_LHA'); h=t.split('\n'); leaf=[l for l in h if l.startswith('// Leaf:')][0].replace('QAEXK_N@Z','QAEXI_N@Z')
        b=re.sub(r'(void LHA::CEventPlayOptions::\w+\()unsigned long index',r'\1unsigned int index',t[i:])
        return """// LHA::CEventPlayOptions::%s(unsigned int index, bool set) -- set or clear bit `index` (of %d) in Params.%s (+0x%s) and mark it as given in %s (+0x%s)
%s
// Retail: Fable.exe (TLC, VC7.1) @ %s, 24 bytes, thiscall, `ret 8`.
%s
// Callee: %s (`__fastcall`: ecx = index, dl = set, stack = the mask, then the touched mask); it forwards to SetMaskBit 0x00C0AE70 with a bit
//   count of %d, which ORs `1 << index` into the touched mask and sets or clears it in the mask.
// Callers: CSoundEmitterLH::PlaySoundEvent 0x00AABD50 and ::PlaySample 0x00AABF60, one call for every send fader.
"""%(what,bits,prm,w1,'Which'+prm.replace('Send','Send'),w2,leaf,{16:'0x00C0A8A0',8:'0x00C0A8C0'}[bits],NM,helper,bits)+b
    return f
src('00c0a8a0',g('OverrideGainFaderSend',16,'4c','2a','SetMaskBit16 0x00C0AEE0','GainSendFaders'))
src('00c0a8c0',g('OverridePitchFaderSend',8,'4e','2c','SetMaskBit8 0x00C0AF00','PitchSendFaders'))
def h(t):
    t=ren(t); t=re.sub(r'\(landed as\n//   CBitMaskPair_00c0a8c0::\w+ / \w+; NAME_FIXES\.tsv respells them LHA::CEventPlayOptions::\w+ / \w+, the\n//   method names descriptive\)','(OverrideGainFaderSend /\n//   OverridePitchFaderSend, names of the type records)',t)
    return t.replace('OverrideInterruptable 0x00C0A880 (descriptive, new opt-in)','OverrideInterruptable 0x00C0A880')
src('00aabd50',h); src('00aabf60',h)
for a in('00c0a860','00c0a880'): tst(a,ren)
tst('00aabf60',lambda t: re.sub(r'(::?|void )(Override(?:Gain|Pitch)FaderSend)\(unsigned long',r'\1\2(unsigned int',ren(t)))
tst('00aabd50',lambda t: re.sub(r'(::?|void )(Override(?:Gain|Pitch)FaderSend)\(unsigned long',r'\1\2(unsigned int',ren(t)))
def mt(a,m,helper,off,off2,bits):
    return lambda t:"""// Behaviour test of 0x%s LHA::CEventPlayOptions::%s, run on the row's own object.
// The object calls %s; the test defines it, records its four arguments and does what the function in Fable.exe does.
#include <stdio.h>
#include <string.h>
namespace LHA { class CEventPlayOptions { public: void %s(unsigned int index, bool set); }; }   // the row
static unsigned long g_index; static bool g_set; static unsigned short* g_mask; static unsigned short* g_touched; static int g_calls;
void __fastcall %s(unsigned long index, bool set, unsigned short* mask, unsigned short* touched)
{
    g_index = index; g_set = set; g_mask = mask; g_touched = touched; ++g_calls;
    if (index >= %d) return;
    unsigned short bit = (unsigned short)(1 << index); *touched |= bit; if (set) *mask |= bit; else *mask &= (unsigned short)~bit;
}
int main()
{
    unsigned char w[0x60], was[0x60]; int i; for (i = 0; i < 0x60; ++i) was[i] = w[i] = (unsigned char)(i * 7 + 3);
    unsigned short& mask = *(unsigned short*)(w + 0x%s); unsigned short& touched = *(unsigned short*)(w + 0x%s);
    mask = 0x00F0; touched = 0; LHA::CEventPlayOptions* o = (LHA::CEventPlayOptions*)w; bool ok = true;
    o->%s(3, true); ok &= g_index == 3 && g_set && g_mask == &mask && g_touched == &touched && mask == 0x00F8 && touched == 0x0008;
    o->%s(5, false); ok &= g_index == 5 && !g_set && mask == 0x00D8 && touched == 0x0028;
    o->%s(31, true); ok &= g_index == 31 && g_set && mask == 0x00D8 && touched == 0x0028 && g_calls == 3;
    for (i = 0; i < 0x60; ++i) if (i != 0x%s && i != 0x%s + 1 && i != 0x%s && i != 0x%s + 1) ok &= w[i] == was[i];
    printf(ok ? "%s\\n" : "%s_TEST FAIL\\n"); return !ok;
}
"""%(a.upper(),m,helper,m,helper,bits,off,off2,m,m,m,off,off,off2,off2,C()[a]['PassPattern'],a)
tst('00c0a8a0',mt('00c0a8a0','OverrideGainFaderSend','SetMaskBit16','4c','2a',16)); tst('00c0a8c0',mt('00c0a8c0','OverridePitchFaderSend','SetMaskBit8','4e','2c',8))
open(st+'rows','w').write(' '.join(done)); print(done)

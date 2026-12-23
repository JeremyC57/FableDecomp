# the five callers and the test of 0x00471CC5
import re
B='/opt/fable_lane/p9_b4/'
exec(open(B+'k_v3/src1.py').read().split("# type, clear")[0].split('D=')[0]); 
def dr(a): t=open(B+'x/v3/%s.cpp'%a).read(); l,r=t.split('\n',1); return l+'\n',r.rstrip('\n')+'\n'
def put(k,a,s): open(B+'k10/%s/%s.cpp'%(k,a),'w').write(s)
H={
'00460a61':'''// CSoundDef::operator=(const CSoundDef&) -- memberwise copy: the parent def part, the five entry vectors, then the atmos damping pair and the distance-model curve; returns *this
%s// Retail: Fable.exe (TLC, VC7.1) @ 0x00460A61, 105 bytes; size TU (every copy goes through eax)
// Identity: the 5-byte `jmp 0x00460A61` right before it is slot 19 (Copy) of CSoundDef's class table 0x012349B4.
// Callees: CParentDefClassBase::operator= 0x00431ED0; operator= of vector<CSoundBankEntry> 0x00460ACA, vector<CAtmosBankEntry> 0x00460C41,
//   vector<CMusicEntry> 0x00460D75, vector<CMusicSetEntry> 0x00460EB5 and vector<CReverbEnvironmentEntry> 0x00461017.
// Form: engine/CSoundDef.h with the vectors of the real entry types.
''',
'00471a77':'''// COpinionDeedEffectsDef::operator=(const COpinionDeedEffectsDef&) -- memberwise copy: deed timing, the effects list, reactions, warning texts and eleven one-bit flags; returns *this
%s// Retail: Fable.exe (TLC, VC7.1) @ 0x00471A77, 252 bytes; size TU
// Identity: the 5-byte jump 0x00471A72 to it is COpinionDeedEffectsDef::Copy.
// Callees: CParentDefClassBase::operator= 0x00431ED0, list<COpinionTransientOffset>::operator= 0x00471B73,
//   vector<COpinionDeedReactionDef>::operator= 0x00471CC5, vector<CCharString>::operator= 0x00432EE9.
// Form: engine/COpinionDeedEffectsDef.h.
''',
'004e2ecf':'''// CExplosionDef::operator=(const CExplosionDef&) -- def copy: the CDefClassBase part, then the fields in declaration order; returns *this
%s// Retail: Fable.exe (TLC, VC7.1) @ 0x004E2ECF, 135 bytes; size TU
// Identity: reached through the 5-byte jump 0x004E2ECA in slot 19 (Copy) of the class table 0x012425F4 of CExplosionDef.
// Callees: CDefClassBase::operator= 0x00431F10, vector<CExplosionRing>::operator= 0x004E2F56.
// Form: engine/CExplosionDef.h; RumbleStrength and RumbleLength are its members of the Ego_r.pdb enums EQuakeStrength and EQuakeLength.
''',
'004e6f0b':'''// CHeroMorphDef::operator=(const CHeroMorphDef&) -- def copy: the CDefClassBase part, then the four morph maps in declaration order; returns *this
%s// Retail: Fable.exe (TLC, VC7.1) @ 0x004E6F0B, 105 bytes; size TU
// Identity: reached through the 5-byte jump 0x004E6F06 in slot 19 (Copy) of the class table 0x01242BCC of CHeroMorphDef.
// Callees: CDefClassBase::operator= 0x00431F10 and operator= of the maps' vectors: 0x004E6F74 (TextureMorphs +0x28), 0x004E72C8
//   (SkeletalMorphs +0x38), 0x004E711E (ParticleMorphs +0x48 and IdleParticleMorphs +0x58).
// Shape: each map is copied in place: its vector's operator=, nothing for the empty comparator, then the Dirty byte at +0x0D.
// Form: engine/CTCHeroMorph.h.
''',
'004e5f51':'''// CReplaceableMeshDef::Copy(const CDefClassBase*) -- assigns the other def: the CDefClassBase part and the mesh list
%s// Retail: Fable.exe (TLC, VC7.1) @ 0x004E5F51
// Name: Ego_r.pdb ?Copy@CReplaceableMeshDef@@UAEXPBVCDefClassBase@@@Z; the function is slot 19 of the class table 0x012430BC of CReplaceableMeshDef.
// Callees: CDefClassBase::operator= 0x00431F10, vector<CEngineGraphic>::operator= 0x004E5F70 (Meshes.Vector +0x28).
// Form: engine/CReplaceableMeshDef.h; the assignment of the class is the compiler's own, expanded in place.
'''}
for a,h in H.items():
    l,b=dr(a); put('src',a,h%l+b)

def obj_test(a,title,cls,size,base,decl,call,vecs,fwd,ranges,extra=''):
    """vecs: (c++ type, offset) in call order; ranges: bytes that must be copied"""
    T=[]; [T.append(t) for t,_ in vecs if t not in T]
    s='// Behaviour test for 0x%s %s: the base part and the containers are assigned in order, each member from its own place in the source; the plain fields are copied.\n// Links with the row\'s object: the function is declared only; the called assignments are stubs that log what they get.\n#include <stdio.h>\n#include <string.h>\n\n'%(a.upper(),title)
    s+='class %s { public: %s& operator=(const %s&); };\n'%(base,base,base)+fwd
    s+='namespace std {\ntemplate <class _T1, class _T2> struct pair;\ntemplate <class _Tp> class allocator;\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class vector { public: vector& operator=(const vector&); };\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class list { public: list& operator=(const list&); };\n}\n'
    s+=decl+'''
static int g_calls = 0;
static const char* g_to[8];
static const char* g_from[8];
static void Log(const void* to, const void* from) { if (g_calls < 8) { g_to[g_calls] = (const char*)to; g_from[g_calls] = (const char*)from; } ++g_calls; }
%s& %s::operator=(const %s& other) { Log(this, &other); return *this; }
namespace std {
'''%(base,base,base)
    for t in T:
        k,e=re.match(r'(vector|list)<(.*)>$',t).groups(); e=e.strip()
        s+='template <> %s<%s >& %s<%s >::operator=(const %s<%s >& other) { Log(this, &other); return *this; }\n'%(k,e,k,e,k,e)
    n=len(vecs)+1
    s+='''}
#define CHECK(c) if (!(c)) { printf("FAIL line %%d\\n", __LINE__); return 1; }

int main()
{
    static unsigned long fromWords[%d], toWords[%d];
    char* from = (char*)fromWords;
    char* to = (char*)toWords;
    static const int offsets[%d] = { %s };          // the base part, then the containers, in call order
    static const int copied[][2] = { %s };          // first byte and length of the plain fields
    for (int i = 0; i < %d; ++i) { from[i] = (char)(i * 7 + 1); to[i] = (char)0xEE; }
%s
    CHECK(g_calls == %d);
    for (int c = 0; c < %d; ++c) CHECK(g_to[c] == to + offsets[c] && g_from[c] == from + offsets[c]);
    for (int r = 0; r < (int)(sizeof(copied) / sizeof(copied[0])); ++r) CHECK(memcmp(to + copied[r][0], from + copied[r][0], copied[r][1]) == 0);
%s
    printf("%s\\n");
    return 0;
}
'''%(size//4,size//4,n,', '.join(['0']+['0x%X'%o for _,o in vecs]),', '.join('{ 0x%X, %d }'%r for r in ranges),size,call,n,n,extra,PP(a))
    put('tst',a,s)
def asg(c): return 'class %s { public: %s& operator=(const %s&); };\n'%(c,c,c)
def ca(c): return '    CHECK(&(*(%s*)to = *(const %s*)from) == (%s*)to);'%(c,c,c)
obj_test('00460a61','CSoundDef::operator=','CSoundDef',0x84,'CParentDefClassBase',asg('CSoundDef'),ca('CSoundDef'),
 [('vector<CSoundBankEntry>',0x3c),('vector<CAtmosBankEntry>',0x48),('vector<CMusicEntry>',0x54),('vector<CMusicSetEntry>',0x60),('vector<CReverbEnvironmentEntry>',0x6c)],
 'class CSoundBankEntry; class CAtmosBankEntry; class CMusicEntry; class CMusicSetEntry; class CReverbEnvironmentEntry;\n',[(0x78,12)])
obj_test('00471a77','COpinionDeedEffectsDef::operator=','COpinionDeedEffectsDef',0x80,'CParentDefClassBase',asg('COpinionDeedEffectsDef'),ca('COpinionDeedEffectsDef'),
 [('list<COpinionTransientOffset>',0x4c),('vector<COpinionDeedReactionDef>',0x54),('vector<CCharString>',0x64)],
 'class COpinionTransientOffset; class COpinionDeedReactionDef; class CCharString;\n',[(0x3c,16),(0x50,4),(0x60,4),(0x70,12)],'''    for (int mask = 0; mask < 0x800; ++mask) {       // eleven one-bit flags at +0x7C; the other bits of the target stay
        *(unsigned short*)(from + 0x7C) = (unsigned short)mask;
        *(unsigned short*)(to + 0x7C) = (unsigned short)(0xF800 | (~mask & 0x7FF));
        *(COpinionDeedEffectsDef*)to = *(const COpinionDeedEffectsDef*)from;
        CHECK(*(unsigned short*)(to + 0x7C) == (0xF800 | mask));
    }''')
obj_test('004e2ecf','CExplosionDef::operator=','CExplosionDef',0x70,'CDefClassBase',asg('CExplosionDef'),ca('CExplosionDef'),
 [('vector<CExplosionRing>',0x58)],'class CExplosionRing;\n',[(0x28,16),(0x38,1),(0x3c,28),(0x64,3),(0x68,8)])
obj_test('004e6f0b','CHeroMorphDef::operator=','CHeroMorphDef',0x68,'CDefClassBase',asg('CHeroMorphDef'),ca('CHeroMorphDef'),
 [('vector<std::pair<EHeroMorphType, CTextureMorphEntry> >',0x28),('vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >',0x38),('vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >',0x48),('vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >',0x58)],
 'enum EHeroMorphType { };\nclass CTextureMorphEntry;\nclass CSkeletalMorphs { public: class CEntry; };\nclass CParticleMorphs { public: class CEntry; };\n',[(0x35,1),(0x45,1),(0x55,1),(0x65,1)])
obj_test('004e5f51','CReplaceableMeshDef::Copy','CReplaceableMeshDef',0x34,'CDefClassBase','class CReplaceableMeshDef { public: virtual void Copy(const CDefClassBase*); };\n',
 '    ((CReplaceableMeshDef*)to)->CReplaceableMeshDef::Copy((const CDefClassBase*)from);',[('vector<CEngineGraphic>',0x28)],'class CEngineGraphic;\n',[],'')
t=open(B+'k10/tst/004e5f51.cpp').read(); t=re.sub(r"    static const int copied.*\n",'',t); t=re.sub(r"    for \(int r = 0.*\n",'',t); t=t.replace('; the plain fields are copied',''); open(B+'k10/tst/004e5f51.cpp','w').write(t)

put('tst','00471cc5','''// Behaviour test for 0x00471CC5 std::vector<COpinionDeedReactionDef>::operator=(const vector&): grow (new block, old one cleared), shrink, fill in place, self assignment.
// Links with the row's object: operator= is declared only. _M_allocate_and_copy, _M_clear and the element's copy constructor, assignment and virtual destructor are counting stubs.
#include <stdio.h>

class COpinionDeedReactionDef {
public:
    COpinionDeedReactionDef() { }
    virtual ~COpinionDeedReactionDef();
    unsigned long Words[19];
    COpinionDeedReactionDef(const COpinionDeedReactionDef&);
    COpinionDeedReactionDef& operator=(const COpinionDeedReactionDef&);
};
typedef COpinionDeedReactionDef Element;
typedef char ElementSize[sizeof(Element) == 80 ? 1 : -1];
static int g_copied = 0, g_assigned = 0, g_destroyed = 0, g_allocated = 0, g_cleared = 0;
static const Element* g_gone[8];
Element::COpinionDeedReactionDef(const Element& other) { ++g_copied; Words[18] = other.Words[18]; }
Element& Element::operator=(const Element& other) { ++g_assigned; Words[18] = other.Words[18]; return *this; }
Element::~COpinionDeedReactionDef() { if (g_destroyed < 8) g_gone[g_destroyed] = this; ++g_destroyed; }

static Element g_block[3];
namespace std {
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    vector& operator=(const vector&);
protected:
    template <class _ForwardIter> _Tp* _M_allocate_and_copy(unsigned int, _ForwardIter, _ForwardIter);
    void _M_clear();
};
template <> vector<Element>& vector<Element>::operator=(const vector<Element>&);      // the row's object defines it
template <> template <> Element* vector<Element>::_M_allocate_and_copy<const Element*>(unsigned int n, const Element* first, const Element* last)
{
    ++g_allocated;
    if (n != 3 || last - first != 3) return 0;
    for (int i = 0; i < 3; ++i) g_block[i].Words[18] = first[i].Words[18];
    return g_block;
}
template <> void vector<Element>::_M_clear() { ++g_cleared; }
}

static bool Same(const std::vector<Element>& v, const Element* from, int n)
{
    if (v._M_finish - v._M_start != n) return false;
    for (int i = 0; i < n; ++i) if (v._M_start[i].Words[18] != from[i].Words[18]) return false;
    return true;
}
#define CHECK(c) if (!(c)) { printf("FAIL line %d\\n", __LINE__); return 1; }

int main()
{
    static Element data[3], other[5];
    std::vector<Element> source, target;
    for (int i = 0; i < 3; ++i) data[i].Words[18] = 100 + i;
    for (int j = 0; j < 5; ++j) other[j].Words[18] = 50 + j;
    source._M_start = data; source._M_finish = source._M_end_of_storage = data + 3;

    target._M_start = 0; target._M_finish = 0; target._M_end_of_storage = 0;      // grow: no room
    CHECK(&(target = source) == &target);
    CHECK(g_allocated == 1 && g_cleared == 1 && g_assigned == 0 && target._M_start == g_block && target._M_end_of_storage == g_block + 3 && Same(target, data, 3));

    target = target;                                                              // self assignment
    CHECK(g_allocated == 1 && g_cleared == 1 && g_assigned == 0 && g_copied == 0 && g_destroyed == 0);

    target._M_start = other; target._M_finish = target._M_end_of_storage = other + 5;   // shrink: three assigned, two destroyed
    target = source;
    CHECK(g_assigned == 3 && g_copied == 0 && g_destroyed == 2 && g_gone[0] == other + 3 && g_gone[1] == other + 4 && Same(target, data, 3));

    g_assigned = 0;                                                               // fill in place: one assigned, two copy-constructed
    target._M_finish = other + 1;
    target = source;
    CHECK(g_assigned == 1 && g_copied == 2 && g_destroyed == 2 && Same(target, data, 3) && target._M_end_of_storage == other + 5);
    CHECK(g_allocated == 1 && g_cleared == 1);

    printf("%s\\n");
    return 0;
}
'''.replace('printf("%s\\n");\n    return 0;','printf("'+PP('00471cc5')+'\\n");\n    return 0;'))

B='/opt/fable_lane/p9_b4/k10/tst/'
BASE='''#include <stdio.h>
#include <string.h>
#include <new.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
%(defs)s#include "fable_string.h"
#include "engine/%(hdr)s.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"

typedef %(cls)s Element;
static int g_copied = 0, g_assigned = 0, g_destroyed = 0;

// Link stand-ins for the base chain: the objects hold the element's vftable, so its slots need definitions. Only the copies, the assignments
// and the destructor are called.
CDefPointeeBase& CDefPointeeBase::operator=(const CDefPointeeBase&) { return *this; }
%(base)s
'''
S={
'0047832d':('CAppearanceModifierScalingDef','CAppearanceModifierScalingDef','','Attractiveness','_M_allocate_and_copy, _M_clear and the base class are counting stubs.','g_destroyed == 2'),
'0047857d':('CAbilityTrackDef','CAbilityTrackDef','#define FABLE_RETAIL_CABILITYTRACKDEF_MEMBERS\n#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS\n#define FABLE_RETAIL_CABILITYTRACKDEF_LEVEL_VECTOR_DECLS\n','MaxedOutDescription','_M_allocate_and_copy, _M_clear, the Abilities vector\'s members and the base class are counting stubs.','g_levelsAssigned == 1'),
'004788ca':('CAbilityTrackLevelDef','CAbilityTrackLevelDef','#define FABLE_RETAIL_STLP_DESTROY_RANGE_FASTCALL_DECL\n#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS\n','ExperienceCost','_M_allocate_and_copy, _M_clear, the range _Destroy and the base class are counting stubs.','g_destroyed == 2')}
STUB=open('/opt/fable_lane/p9_b4/k_vc/stubs.txt').read()
for a,(cls,hdr,defs,mem,what,chk) in S.items():
    t='// Behaviour test for 0x%s std::vector<%s>::operator=(const vector&): grow (new block, old one cleared), shrink, fill in place, self assignment.\n// Links with the row\'s object: operator= is declared only. %s\n'%(a.upper(),cls,what)
    t+=BASE.replace('CDefPointeeBase& CDefPointeeBase::operator=(const CDefPointeeBase&) { return *this; }\n','')%dict(defs=defs,hdr=hdr,cls=cls,base=STUB)
    own='CAbilityTrackLevelDef' if a=='0047857d' else cls
    for c in ([own,cls] if a=='0047857d' else [cls]):
        t+='void %s::Transfer(CPersistContext&) { }\nvoid %s::Copy(const CDefClassBase*) { }\nunsigned long %s::GetSizeofClass() { return 0; }\n'%(c,c,c)
    if a=='0047857d': t+='''CAbilityTrackDef::~CAbilityTrackDef() { }
static int g_levelsAssigned = 0;
namespace std {
template <> vector<CAbilityTrackLevelDef>& vector<CAbilityTrackLevelDef>::operator=(const vector<CAbilityTrackLevelDef>&) { ++g_levelsAssigned; return *this; }
template <> _Vector_base<CAbilityTrackLevelDef, allocator<CAbilityTrackLevelDef> >::_Vector_base(size_t, const allocator<CAbilityTrackLevelDef>& a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, (CAbilityTrackLevelDef*)0) { }
}
'''
    t+='''
static int g_allocated = 0, g_cleared = 0;
static double g_rawBlock[4 * sizeof(Element) / 8 + 1], g_rawData[3 * sizeof(Element) / 8 + 1], g_rawZero[sizeof(Element) / 8 + 1];
static Element* const g_block = (Element*)g_rawBlock;
static void Build(Element* p, int n) { for (int i = 0; i < n; ++i) new (&p[i]) Element(*(const Element*)g_rawZero); }
namespace std {
template <> vector<Element>& vector<Element>::operator=(const vector<Element>&);      // the row's object defines it
template <> template <> Element* vector<Element>::_M_allocate_and_copy<const Element*>(size_type n, const Element* first, const Element* last)
{
    ++g_allocated;
    if (n != 3 || last - first != 3) return 0;
    for (int i = 0; i < 3; ++i) g_block[i].%(m)s = first[i].%(m)s;
    return g_block;
}
template <> void vector<Element>::_M_clear() { ++g_cleared; }
%(d)s}

struct Words { Element* start; Element* finish; Element* end; };      // the three pointers of the vector
static bool Same(const Words& v, const Element* from, int n)
{
    if (v.finish - v.start != n) return false;
    for (int i = 0; i < n; ++i) if (v.start[i].%(m)s != from[i].%(m)s) return false;
    return true;
}
static void Reset() { g_copied = g_assigned = g_destroyed = g_allocated = g_cleared = 0; }
#define CHECK(c) if (!(c)) { printf("FAIL line %%d\\n", __LINE__); return 1; }

int main()
{
    Element* data = (Element*)g_rawData;
    Build(data, 3); Build(g_block, 3);
    for (int i = 0; i < 3; ++i) data[i].%(m)s = 100 + i;
    Words s = { data, data + 3, data + 3 }, t = { 0, 0, 0 };
    std::vector<Element>& source = *(std::vector<Element>*)&s;
    std::vector<Element>& target = *(std::vector<Element>*)&t;

    Reset();                                     // grow: no room for three
    CHECK(&(target = source) == &target);
    CHECK(g_allocated == 1 && g_cleared == 1 && t.start == g_block && t.end == g_block + 3 && Same(t, data, 3));

    Reset();                                     // self assignment
    target = target;
    CHECK(g_allocated == 0 && g_cleared == 0 && g_assigned == 0 && Same(t, data, 3));

    Reset();                                     // shrink: one assigned, two destroyed
    data[0].%(m)s = 7;
    s.finish = data + 1;
    target = source;
    CHECK(g_allocated == 0 && g_assigned == 1 && %(chk)s && Same(t, data, 1));

    Reset();                                     // fill in place: one assigned, two copy-constructed
    s.finish = data + 3;
    target = source;
    CHECK(g_allocated == 0 && g_assigned == 1 && g_copied == 2 && Same(t, data, 3));

    printf("%(a)s_TEST PASS\\n");
    return 0;
}
'''%dict(m=mem,chk=chk,a=a,d='template <> void FABLE_FASTCALL _Destroy<Element*>(Element* first, Element* last) { g_destroyed += last - first; }\n' if a=='004788ca' else '')
    open(B+a+'.cpp','w').write(t)

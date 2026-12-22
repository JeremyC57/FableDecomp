// Behaviour test for 0x0047857D std::vector<CAbilityTrackDef>::operator=(const vector&): grow (new block, old one cleared), shrink, fill in place, self assignment.
// Links with the row's object: operator= is declared only. _M_allocate_and_copy, _M_clear, the Abilities vector's members and the base class are counting stubs.
#include <stdio.h>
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
#define FABLE_RETAIL_CABILITYTRACKDEF_MEMBERS
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS
#define FABLE_RETAIL_CABILITYTRACKDEF_LEVEL_VECTOR_DECLS
#include "fable_string.h"
#include "engine/CAbilityTrackDef.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"

typedef CAbilityTrackDef Element;
static int g_copied = 0, g_assigned = 0, g_destroyed = 0;

// Link stand-ins for the base chain: the objects hold the element's vftable, so its slots need definitions. Only the copies, the assignments
// and the destructor are called.
void CIVCountedPointeeBase::Delete() const { }
CResource::~CResource() { }
bool CResource::UnloadResource() { return false; }
unsigned long CResource::GetUnloadableMemory() const { return 0; }
bool CResource::IsResourceLoaded() const { return false; }
void CResource::OnResourceLoaded() { }
bool CResource::CanAbortResourceLoad(long) const { return false; }
void CResource::OnResourceLoadAborted() { }
unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
void CResource::ResetDebugMemoryInUse() { }
typedef CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> > SubDefMap;
CDefClassBase::CDefClassBase(const CDefClassBase& other) : CDefPointeeBase(other) { }
bool CDefClassBase::UnloadResource() { return false; }
CDefString CDefClassBase::GetInstantiationName() const { return CDefString(); }
void CDefClassBase::SetInstantiationName(CDefString) { }
void CDefClassBase::AddSubDef(const CCharString&, long, long) { }
void CDefClassBase::RemoveSubDef(const CCharString&) { }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { return 0; }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CDefClassBase::IsParentDef() const { return false; }
void CDefClassBase::PostTransfer() { }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { }
SubDefMap* CDefClassBase::GetPSubDefInfoMap() { return 0; }
CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase& other) : CDefClassBase(other) { ++g_copied; }
CParentDefClassBase& CParentDefClassBase::operator=(const CParentDefClassBase&) { ++g_assigned; return *this; }
CParentDefClassBase::~CParentDefClassBase() { ++g_destroyed; }
CDefString CParentDefClassBase::GetInstantiationName() const { return CDefString(); }
void CParentDefClassBase::SetInstantiationName(CDefString) { }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { }
void CParentDefClassBase::RemoveSubDef(const CCharString&) { }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CParentDefClassBase::IsParentDef() const { return true; }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { }
SubDefMap* CParentDefClassBase::GetPSubDefInfoMap() { return 0; }

void CAbilityTrackLevelDef::Transfer(CPersistContext&) { }
void CAbilityTrackLevelDef::Copy(const CDefClassBase*) { }
unsigned long CAbilityTrackLevelDef::GetSizeofClass() { return 0; }
void CAbilityTrackDef::Transfer(CPersistContext&) { }
void CAbilityTrackDef::Copy(const CDefClassBase*) { }
unsigned long CAbilityTrackDef::GetSizeofClass() { return 0; }
CAbilityTrackDef::~CAbilityTrackDef() { }
static int g_levelsAssigned = 0;
namespace std {
template <> vector<CAbilityTrackLevelDef>& vector<CAbilityTrackLevelDef>::operator=(const vector<CAbilityTrackLevelDef>&) { ++g_levelsAssigned; return *this; }
template <> _Vector_base<CAbilityTrackLevelDef, allocator<CAbilityTrackLevelDef> >::_Vector_base(size_t, const allocator<CAbilityTrackLevelDef>& a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, (CAbilityTrackLevelDef*)0) { }
}

static int g_allocated = 0, g_cleared = 0;
static double g_rawBlock[4 * sizeof(Element) / 8 + 1], g_rawData[3 * sizeof(Element) / 8 + 1], g_rawZero[sizeof(Element) / 8 + 1];
static Element* const g_block = (Element*)g_rawBlock;
Element& (Element::*g_elementAssign)(const Element&) = &Element::operator=;     // the row calls it out of line (0x0047889D): this object supplies the generated one
static void Build(Element* p, int n) { for (int i = 0; i < n; ++i) new (&p[i]) Element(*(const Element*)g_rawZero); }
namespace std {
template <> vector<Element>& vector<Element>::operator=(const vector<Element>&);      // the row's object defines it
template <> template <> Element* vector<Element>::_M_allocate_and_copy<const Element*>(size_type n, const Element* first, const Element* last)
{
    ++g_allocated;
    if (n != 3 || last - first != 3) return 0;
    for (int i = 0; i < 3; ++i) g_block[i].MaxedOutDescription = first[i].MaxedOutDescription;
    return g_block;
}
template <> void vector<Element>::_M_clear() { ++g_cleared; }
}

struct Words { Element* start; Element* finish; Element* end; };      // the three pointers of the vector
static bool Same(const Words& v, const Element* from, int n)
{
    if (v.finish - v.start != n) return false;
    for (int i = 0; i < n; ++i) if (v.start[i].MaxedOutDescription != from[i].MaxedOutDescription) return false;
    return true;
}
static void Reset() { g_copied = g_assigned = g_destroyed = g_allocated = g_cleared = 0; }
#define CHECK(c) if (!(c)) { printf("FAIL line %d\n", __LINE__); return 1; }

int main()
{
    Element* data = (Element*)g_rawData;
    Build(data, 3); Build(g_block, 3);
    for (int i = 0; i < 3; ++i) data[i].MaxedOutDescription = 100 + i;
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
    data[0].MaxedOutDescription = 7;
    s.finish = data + 1;
    target = source;
    CHECK(g_allocated == 0 && g_assigned == 1 && g_levelsAssigned == 1 && Same(t, data, 1));

    Reset();                                     // fill in place: one assigned, two copy-constructed
    s.finish = data + 3;
    target = source;
    CHECK(g_allocated == 0 && g_assigned == 1 && g_copied == 2 && Same(t, data, 3));

    printf("0047857d_TEST PASS\n");
    return 0;
}

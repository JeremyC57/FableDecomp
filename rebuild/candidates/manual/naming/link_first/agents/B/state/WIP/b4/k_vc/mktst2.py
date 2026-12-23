B='/opt/fable_lane/p9_b4/'
BASE='''#include <stdio.h>
#include <string.h>
#include <stdlib.h>

class CPersistContext; class CCharString; class CDataInputStream; class CDataOutputStream; class CValidateDefinitionInitBase;
template <class K, class T> class CKeyPairCompareLess;
template <class K, class T, class C> class CVectorMap;

// Link stand-ins for the base chain: the row's object holds the element's vftable, so its slots need definitions. None of them is called.
class CDefString { public: long TablePos; };
class CIVCountedPointeeBase { public: virtual void Delete() const; };
void CIVCountedPointeeBase::Delete() const { }
class CResource {
public:
    virtual bool CanAbortResourceLoad(long) const; virtual unsigned long GetDebugMemoryInUse() const; virtual unsigned long GetUnloadableMemory() const;
    virtual bool IsResourceLoaded() const; virtual void OnResourceLoadAborted(); virtual void OnResourceLoaded(); virtual void ResetDebugMemoryInUse();
};
bool CResource::CanAbortResourceLoad(long) const { return false; }
unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
unsigned long CResource::GetUnloadableMemory() const { return 0; }
bool CResource::IsResourceLoaded() const { return false; }
void CResource::OnResourceLoadAborted() { }
void CResource::OnResourceLoaded() { }
void CResource::ResetDebugMemoryInUse() { }
class CDefClassBase {
public:
    class CSubDefInfo;
    virtual void PostTransfer(); virtual bool UnloadResource(); virtual void Validate(const CValidateDefinitionInitBase&, const CCharString&) const;
};
void CDefClassBase::PostTransfer() { }
bool CDefClassBase::UnloadResource() { return false; }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { }

static int g_copied = 0, g_assigned = 0, g_destroyed = 0;
#pragma pack(push, 1)
class CParentDefClassBase {                      // 0x39 bytes, as in retail
public:
    CParentDefClassBase() { memset(m_body, 0, sizeof(m_body)); }
    CParentDefClassBase(const CParentDefClassBase&);
    CParentDefClassBase& operator=(const CParentDefClassBase&);
    virtual ~CParentDefClassBase();
    virtual CDefString GetInstantiationName() const; virtual void SetInstantiationName(CDefString);
    virtual void AddSubDef(const CCharString&, long, long); virtual void RemoveSubDef(const CCharString&);
    virtual CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&); virtual const CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&) const;
    virtual bool IsParentDef() const; virtual void InternalSaveBinary(CDataOutputStream&); virtual void InternalLoadBinary(CDataInputStream&);
    virtual CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* GetPSubDefInfoMap();
    unsigned char m_body[0x35];
};
#pragma pack(pop)
CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase& other) { ++g_copied; memcpy(m_body, other.m_body, sizeof(m_body)); }
CParentDefClassBase& CParentDefClassBase::operator=(const CParentDefClassBase& other) { ++g_assigned; memcpy(m_body, other.m_body, sizeof(m_body)); return *this; }
CParentDefClassBase::~CParentDefClassBase() { ++g_destroyed; }
CDefString CParentDefClassBase::GetInstantiationName() const { CDefString s; s.TablePos = 0; return s; }
void CParentDefClassBase::SetInstantiationName(CDefString) { }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { }
void CParentDefClassBase::RemoveSubDef(const CCharString&) { }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CParentDefClassBase::IsParentDef() const { return true; }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap() { return 0; }

namespace std {
template <class _Tp> class allocator { };
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Vector_base() { _M_start = _M_finish = _M_end_of_storage = 0; }
    _Vector_base(unsigned int __n, const _Alloc& __a);
    _Tp* _M_start; _Tp* _M_finish; _Tp* _M_end_of_storage;
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    vector() { }
    vector& operator=(const vector&);
protected:
    template <class _ForwardIterator> _Tp* _M_allocate_and_copy(unsigned int __n, _ForwardIterator __first, _ForwardIterator __last);
    void _M_clear();
};
}
'''
LEVEL='''class %s : public CParentDefClassBase {       // 0x48 bytes
public:
    %s() { }
    virtual void Transfer(CPersistContext&); virtual void Copy(const CDefClassBase*); virtual unsigned long GetSizeofClass();
    long m_values[3];
};
void %s::Transfer(CPersistContext&) { }
void %s::Copy(const CDefClassBase*) { }
unsigned long %s::GetSizeofClass() { return 0; }
'''
TRACK='''class CAbilityTrackDef : public CParentDefClassBase {            // 0x50 bytes
public:
    CAbilityTrackDef() { }
    virtual ~CAbilityTrackDef();
    virtual void Transfer(CPersistContext&); virtual void Copy(const CDefClassBase*); virtual unsigned long GetSizeofClass();
    long m_values[1];
    std::vector<CAbilityTrackLevelDef> m_levels;
    long m_last;
};
CAbilityTrackDef::~CAbilityTrackDef() { }
void CAbilityTrackDef::Transfer(CPersistContext&) { }
void CAbilityTrackDef::Copy(const CDefClassBase*) { }
unsigned long CAbilityTrackDef::GetSizeofClass() { return 0; }
static int g_levelsAssigned = 0;
namespace std {
template <> vector<CAbilityTrackLevelDef>& vector<CAbilityTrackLevelDef>::operator=(const vector<CAbilityTrackLevelDef>&) { ++g_levelsAssigned; return *this; }
template <> _Vector_base<CAbilityTrackLevelDef, allocator<CAbilityTrackLevelDef> >::_Vector_base(unsigned int, const allocator<CAbilityTrackLevelDef>&) { _M_start = _M_finish = _M_end_of_storage = 0; }
}
'''
for a,T,ex in (('0047832d','CAppearanceModifierScalingDef',''),('0047857d','CAbilityTrackDef','t'),('004788ca','CAbilityTrackLevelDef','d')):
    s='// Behaviour test for 0x%s std::vector<%s>::operator=(const vector&): grow (new block, old one cleared), shrink, fill in place, self assignment.\n// Links with the row\'s object: operator= is declared only. _M_allocate_and_copy, _M_clear%s and the base class are counting stubs.\n'%(a.upper(),T,', the range _Destroy' if ex=='d' else '')
    s+=BASE+'\n'
    if ex=='t':
        s+=LEVEL%(('CAbilityTrackLevelDef',)*5)+TRACK
        s+='static CAbilityTrackLevelDef g_level;            // its vftable and deleting destructor are needed by the row\'s object\n'
    else: s+=LEVEL%((T,)*5)
    s+='typedef %s Element;\n\nstatic int g_allocated = 0, g_cleared = 0;\nstatic Element g_block[4];\nnamespace std {\n'%T
    s+='template <> template <> Element* vector<Element>::_M_allocate_and_copy<const Element*>(unsigned int n, const Element* first, const Element* last)\n{\n    ++g_allocated;\n    if (n != 3 || last - first != 3) return 0;\n    for (int i = 0; i < 3; ++i) g_block[i].m_values[0] = first[i].m_values[0];\n    return g_block;\n}\n'
    s+='template <> void vector<Element>::_M_clear() { ++g_cleared; }\n'
    if ex=='d': s+='template <class _ForwardIterator> void __fastcall _Destroy(_ForwardIterator first, _ForwardIterator last);\ntemplate <> void __fastcall _Destroy<Element*>(Element* first, Element* last) { g_destroyed += last - first; }\n'
    s+='}\n\nstatic bool Same(const std::vector<Element>& v, const Element* from, int n)\n{\n    if (v._M_finish - v._M_start != n) return false;\n    for (int i = 0; i < n; ++i) if (v._M_start[i].m_values[0] != from[i].m_values[0]) return false;\n    return true;\n}\nstatic void Reset() { g_copied = g_assigned = g_destroyed = g_allocated = g_cleared = 0; }\n'
    s+='#define CHECK(c) if (!(c)) { printf("FAIL line %d\\n", __LINE__); return 1; }\n\nint main()\n{\n    static Element data[3];\n    for (int i = 0; i < 3; ++i) data[i].m_values[0] = 100 + i;\n    std::vector<Element> source, target;\n    source._M_start = data; source._M_finish = source._M_end_of_storage = data + 3;\n\n'
    s+='    Reset();                                     // grow: no room for three\n    CHECK(&(target = source) == &target);\n    CHECK(g_allocated == 1 && g_cleared == 1 && target._M_start == g_block && target._M_end_of_storage == g_block + 3 && Same(target, data, 3));\n\n'
    s+='    Reset();                                     // self assignment\n    target = target;\n    CHECK(g_allocated == 0 && g_cleared == 0 && g_assigned == 0 && Same(target, data, 3));\n\n'
    s+='    Reset();                                     // shrink: one assigned, two destroyed\n    data[0].m_values[0] = 7;\n    source._M_finish = data + 1;\n    target = source;\n    CHECK(g_allocated == 0 && g_assigned == 1 && %sSame(target, data, 1));\n\n'%('g_levelsAssigned == 1 && ' if ex=='t' else 'g_destroyed == 2 && ')
    s+='    Reset();                                     // fill in place: one assigned, two copy-constructed\n    source._M_finish = data + 3;\n    target = source;\n    CHECK(g_allocated == 0 && g_assigned == 1 && g_copied == 2 && Same(target, data, 3));\n\n'
    s+='    printf("%s_TEST PASS\\n");\n    return 0;\n}\n'%a
    open(B+'k10/tst/%s.cpp'%a,'w').write(s)

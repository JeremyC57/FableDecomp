#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_TEST_RUMBLE_STRINGS
#define FABLE_TEST_RUMBLE_MANAGER
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_RUMBLE_CREATE_PASS31
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/C3DVector.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCDRumble.h"
#include "engine/CSubDefClassBase.h"
#include "engine/NCreatureActionEvents.h"
#include "stlport/fable_map.h"
class CRumbleDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CRumbleDef"); }
    std::map<EQuakeStrength,float> QuakeIntensities;
    std::map<EQuakeLength,float> QuakeDurations;
};
FABLE_STATIC_ASSERT(sizeof(CRumbleDef)==0x40);

static unsigned created, released;
CResource::CResource()
    : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0)
{
    ++created;
}
CResource::~CResource() { ++released; }
void CIVCountedPointeeBase::Delete() const { abort(); }
bool CResource::UnloadResource() { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
bool CDefClassBase::UnloadResource() { abort(); }
CDefString CDefClassBase::GetInstantiationName() const { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CDefClassBase::AddSubDef(const CCharString&,long,long) { abort(); }
void CDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CDefClassBase::IsParentDef() const { return false; }
void CDefClassBase::PostTransfer() { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&,const CCharString&) const { abort(); }
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> >*
CDefClassBase::GetPSubDefInfoMap() { abort(); }
CDefString CParentDefClassBase::GetInstantiationName() const { return CDefString(); }
void CParentDefClassBase::SetInstantiationName(CDefString)  {  }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long)  {  }
void CParentDefClassBase::RemoveSubDef(const CCharString&)  {  }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&)  { return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CParentDefClassBase::IsParentDef() const { return 0; }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&)  {  }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&)  {  }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap()  { return 0; }
CSubDefClassBase::CSubDefClassBase() {}
CParentDefClassBase::~CParentDefClassBase() {}
namespace std {
// Fixture trees have at most four nodes. Vary the shape using sorted insertion.
template<> inline void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* n, _Rb_tree_node_base*& root)
{
    assert(n && root);
    n->_M_color = true;
}
}


static CDefClassBase::CSubDefInfo info;
static unsigned step, calls, deleted;
static const C3DVector* position;
static float expectedStrength, expectedLength;
static bool expectedGlobal, returnNull;
static long parentRefs, subRefs;
static CGameDefinitionManager* active;

struct TestThing : CThingBaseDef {
    void Transfer(CPersistContext&) { abort(); }
    void Copy(const CDefClassBase*) { abort(); }
    unsigned long GetSizeofClass() { return sizeof(*this); }
    void Delete() const { assert(!IVRefCount); deleted |= 2; }
    const CSubDefInfo* GetPSubDefInfo(const CCharString& name) const {
        assert(step == 1 && !strcmp(name.GetAsCharArray(),"CRumbleDef"));
        ++step;
        return &info;
    }
};
struct TestRumble : CRumbleDef {
    void Transfer(CPersistContext&) { abort(); }
    void Copy(const CDefClassBase*) { abort(); }
    unsigned long GetSizeofClass() { return sizeof(*this); }
    void Delete() const { assert(!IVRefCount); deleted |= 1; }
};
static TestThing* thing;
static TestRumble* rumble;

#ifndef FABLE_TEST_RUMBLE_STRINGS
template<> void CBasicString<char>::SetString(const char* text, unsigned long n)
{
    PData = const_cast<char*>(text);
    StringLength = n;
    DataLength = n + 1;
}
CCharString::CCharString(const char* s, long n)
    : PStringData(new CCharStringData(s, strlen(s)))
{
    assert(s && n == -1);

}
CCharString::~CCharString() { delete PStringData; }
const char CCharString::NullChar = 0;
#endif

#ifndef FABLE_TEST_RUMBLE_MANAGER
CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get() { return *active; }
#endif
CDefPointer<const CDefClassBase>
CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name) const
{
    assert(this == active && !strcmp(name.GetAsCharArray(), "THING_RUMBLE"));
    assert(step == 0);
    ++step;
    CDefPointer<const CDefClassBase> result;
    result.Object = thing;
    ++thing->IVRefCount;
    return result;
}

CCountedPointer<CGameDefinitionManager> CGameDefinitionManager::PClass;
struct Access : CGameDefinitionManager {
    typedef CInstantiatedDefInfo Entry;
    static void set(CGameDefinitionManager* p) { PClass.Data = p; }
};
static Access::Entry* entries[32];
void CDefinitionManager::LoadDef(unsigned long index) const
{
    assert(this == active && index == info.DefIndex && step == 2);
    ++step;
    entries[index]->PDef.Object = rumble;
}

CThing* FABLE_FASTCALL CTCDRumble::Create(const C3DVector& pos, float strength, float length, bool global)
{
    assert(step == 3 && &pos == position && strength == expectedStrength);
    assert(length == expectedLength && global == expectedGlobal);
    assert(thing->IVRefCount == parentRefs+1 && rumble->IVRefCount == subRefs+1 && !deleted);
    ++calls;
    return returnNull ? 0 : reinterpret_cast<CThing*>(thing);
}

int main()
{
    unsigned long data[(sizeof(CGameDefinitionManager)+3)/4] = {0};
    active = reinterpret_cast<CGameDefinitionManager*>(data);
    Access::set(active);
    unsigned long entry[(sizeof(Access::Entry)+3)/4] = {0};
    for (int j=0; j<32; ++j)
        entries[j]=reinterpret_cast<Access::Entry*>(entry);
    *reinterpret_cast<Access::Entry***>(data+0xa4/4)=entries;
    for (unsigned seed = 0; seed != 8192; ++seed) {
        TestThing parent;
        TestRumble child;
        thing = &parent;
        rumble = &child;
        parent.PDefManager = active;
        info.DefIndex = 1+seed%31;
        const EQuakeStrength power = EQuakeStrength(seed%4);
        const EQuakeLength duration = EQuakeLength((seed/4)%4);
        unsigned strengths = seed/16%16, lengths = seed/256%16;
        for (unsigned i=0; i!=4; ++i) {
            if (strengths & (1u<<i))
                child.QuakeIntensities[EQuakeStrength(i)] = (int(i)-1)*0.25f;
            if (lengths & (1u<<i))
                child.QuakeDurations[EQuakeLength(i)] = (4-i)*1.5f;
        }
        expectedStrength = (int(power)-1)*0.25f;
        expectedLength = (4-int(duration))*1.5f;
        expectedGlobal = (seed & 4096) != 0;
        returnNull = (seed & 2) != 0;
        parent.IVRefCount = parentRefs = (seed/8)%3;
        child.IVRefCount = subRefs = (seed/5)%3;
        calls = step = deleted = 0;
        const C3DVector where(1.0f, float(seed), -2.0f);
        position = &where;
        bool found = (strengths & (1u<<power)) && (lengths & (1u<<duration));
        CThing* result = CTCDRumble::Create(where, power, duration, expectedGlobal);
        assert(step == 3 && calls == unsigned(found));
        assert(result == (found && !returnNull ? reinterpret_cast<CThing*>(thing) : 0));
        assert(parent.IVRefCount == parentRefs && child.IVRefCount == subRefs);
        assert(deleted == unsigned((parentRefs ? 0 : 2) + (subRefs ? 0 : 1)));
    }
    Access::set(0);
    assert(created == 16384 && released == created);
    puts("007f1b70_TEST PASS 8192 lookup, creation, counted deletion and failure paths");
    return 0;
}

#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CHeroSoulsCreatureDef.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <new>
typedef CHeroSoulsCreatureDef Element;
static int live=0;
void CIVCountedPointeeBase::Delete() const { std::abort(); }
CResource::CResource() : ResourceList(0),PrevResource(0),NextResource(0),ResourceSize(0),LastUsedFrame(0) { IVRefCount=0; }
CResource::~CResource() {}
bool CResource::UnloadResource(){std::abort();}
unsigned long CResource::GetUnloadableMemory()const{std::abort();}
bool CResource::IsResourceLoaded()const{std::abort();}
void CResource::OnResourceLoaded(){std::abort();}
bool CResource::CanAbortResourceLoad(long)const{std::abort();}
void CResource::OnResourceLoadAborted(){std::abort();}
unsigned long CResource::GetDebugMemoryInUse()const{std::abort();}
void CResource::ResetDebugMemoryInUse(){std::abort();}
bool CDefClassBase::UnloadResource(){std::abort();}
CDefString CDefClassBase::GetInstantiationName()const{std::abort();}
void CDefClassBase::SetInstantiationName(CDefString){std::abort();}
void CDefClassBase::AddSubDef(const CCharString&,long,long){std::abort();}
void CDefClassBase::RemoveSubDef(const CCharString&){std::abort();}
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&){std::abort();}
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&)const{std::abort();}
bool CDefClassBase::IsParentDef()const{std::abort();}
void CDefClassBase::PostTransfer(){std::abort();}
void CDefClassBase::InternalSaveBinary(CDataOutputStream&){std::abort();}
void CDefClassBase::InternalLoadBinary(CDataInputStream&){std::abort();}
void CDefClassBase::Validate(const CValidateDefinitionInitBase&,const CCharString&)const{std::abort();}
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap(){std::abort();}

CSubDefClassBase::CSubDefClassBase() {}
CDefClassBase::CDefClassBase(const CDefClassBase& x):CDefPointeeBase(x) {
    PDefManager=x.PDefManager;GlobalIndex=x.GlobalIndex;
    Setup=x.Setup;Template=x.Template;DefaultValsApplied=x.DefaultValsApplied;
}
CCharString::CCharString():PStringData(0) {++live;}
CCharString::CCharString(const CCharString& x):PStringData(x.PStringData) {++live;}
CCharString::~CCharString() {--live;}
CHeroSoulsCreatureDef::CHeroSoulsCreatureDef():NumCreatures(0) {}
void CHeroSoulsCreatureDef::Transfer(CPersistContext&) {std::abort();}
void CHeroSoulsCreatureDef::Copy(const CDefClassBase*) {std::abort();}
unsigned long CHeroSoulsCreatureDef::GetSizeofClass() {return sizeof(Element);}

CHeroSoulsCreatureDef::~CHeroSoulsCreatureDef() {}
CHeroSoulsCreatureDef::CHeroSoulsCreatureDef(const CHeroSoulsCreatureDef& other)
    : CSubDefClassBase(other), CreatureType(other.CreatureType), Location(other.Location), NumCreatures(other.NumCreatures) {}
int main() {
    unsigned cases = 0;
    for (unsigned count = 0; count <= 24; ++count) {
        for (unsigned prefix = 1; prefix <= 4; ++prefix) {
            for (unsigned seed = 0; seed < 19; ++seed) {
                {
                    Element source;
                    source.GlobalIndex = 0xffffffffu - seed;
                    source.NumCreatures = static_cast<long>(seed) - 9;
                    source.Template = seed & 1;
                    source.Setup = (seed >> 1) & 1;
                    source.DefaultValsApplied = (seed >> 2) & 1;
                    const unsigned slots = prefix + count + 2;
                    unsigned char* raw = static_cast<unsigned char*>(std::malloc(slots * sizeof(Element)));
                    assert(raw);
                    std::memset(raw, 0xa5, slots * sizeof(Element));
                    Element* begin = reinterpret_cast<Element*>(raw + prefix * sizeof(Element));
                    Element* end = std::uninitialized_fill_n(begin, count, source);
                    assert(end == begin + count);
                    assert(live == static_cast<int>(2 + count * 2));
                    for (unsigned i = 0; i < count; ++i) {
                        assert(begin[i].GlobalIndex == source.GlobalIndex && begin[i].NumCreatures == source.NumCreatures);
                        assert(begin[i].Setup == source.Setup && begin[i].Template == source.Template);
                        assert(begin[i].DefaultValsApplied == source.DefaultValsApplied);
                        begin[i].~Element();
                    }
                    for (unsigned b = 0; b < prefix * sizeof(Element); ++b) assert(raw[b] == 0xa5);
                    for (unsigned b = (prefix + count) * sizeof(Element); b < slots * sizeof(Element); ++b) assert(raw[b] == 0xa5);
                    std::free(raw);
                }
                assert(live == 0);
                ++cases;
            }
        }
    }
    std::printf("00f279e0_TEST PASS %u\n", cases);
    return 0;
}

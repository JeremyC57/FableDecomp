// Links the row object: its constructor of CIntelligentPointer<NParticleEngine::CParticleEmitter>, its table and its scalar deleting destructor run; the
// members of CBaseIntelligentPointer and operator new / delete are recorded here.
#include <stdio.h>
#include <stdlib.h>
#include <new>
class CBaseObject;
namespace NParticleEngine { class CParticleEmitter; }
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer();
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;
    void SetPItem(CBaseObject* item);
    CBaseObject* Item;
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: CIntelligentPointer(const CIntelligentPointer& other); };
static int g_base, g_dtor, g_get, g_set, g_new, g_delete, g_order;
static const void *g_baseThis, *g_dtorThis, *g_getThis, *g_setThis, *g_deleted;
static CBaseObject* g_setItem;
CBaseIntelligentPointer::CBaseIntelligentPointer() { ++g_base; g_baseThis = this; Item = 0; g_order = g_order * 10 + 1; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_dtor; g_dtorThis = this; g_order = g_order * 10 + 4; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { ++g_get; g_getThis = this; g_order = g_order * 10 + 2; return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { ++g_set; g_setThis = this; g_setItem = item; Item = item; g_order = g_order * 10 + 3; }
static unsigned long g_storage[2][4];
void* operator new(size_t size) { return size == 8 ? g_storage[g_new++ & 1] : malloc(size); }
void operator delete(void* pointer) { ++g_delete; g_deleted = pointer; g_order = g_order * 10 + 5; }
typedef CIntelligentPointer<NParticleEngine::CParticleEmitter> TPointer;
#define CHECK(x) if (!(x)) { printf("00654daf_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    for (int i = 0; i < 8; ++i) g_storage[i / 4][i % 4] = 0xCDCDCDCD;
    CBaseIntelligentPointer plain;                                   // its first word is the table of the base class
    unsigned long baseTable = *(unsigned long*)&plain;
    g_base = g_order = 0;
    unsigned long source[2] = { 0, 0x07654320 };                     // the source's item; its table is not read
    TPointer* made = new TPointer(*(const TPointer*)source);
    CHECK(g_order == 123 && g_get == 1 && g_getThis == source && g_set == 1 && g_setThis == made)
    CHECK(g_setItem == (CBaseObject*)0x07654320 && source[0] == 0 && source[1] == 0x07654320)
    CHECK(made == (TPointer*)g_storage[0] && g_new == 1 && g_base == 1 && g_baseThis == made)
    CHECK(g_storage[0][2] == 0xCDCDCDCD && g_storage[0][3] == 0xCDCDCDCD)                 // 8 bytes, nothing behind them
    CHECK(g_storage[0][0] != baseTable && g_storage[0][0] != 0xCDCDCDCD)                  // the table of this instance
    CHECK(g_dtor == 0 && g_delete == 0)
    g_order = 0;
    made->~TPointer();
    CHECK(g_dtor == 1 && g_dtorThis == made && g_delete == 0 && g_order == 4)
    g_order = 0;
    CBaseIntelligentPointer* asBase = made;                          // through slot 0 of the table: destroy, then free
    delete asBase;
    CHECK(g_dtor == 2 && g_dtorThis == made && g_delete == 1 && g_deleted == made && g_order == 45)
    printf("00654daf_TEST PASS\n");
    return 0;
}

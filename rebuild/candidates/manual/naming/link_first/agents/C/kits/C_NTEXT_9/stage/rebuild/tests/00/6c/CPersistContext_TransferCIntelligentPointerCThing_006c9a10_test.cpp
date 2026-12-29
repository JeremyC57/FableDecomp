// Links the row object: CPersistContext::Transfer<CIntelligentPointer<CThing> >: every mode, the order of the calls, one default pointer made and gone each time.
#include <stdio.h>
#include <string.h>
#include "engine/CPersistContext_TransferableComponent.h"
class CThing; class CBaseObject; class CMemoryDataInputStream; class CDataOutputStream;
static int g_order, g_made, g_gone, g_wrong; static const char* g_name;
class CBaseIntelligentPointer { public: CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer(); CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item); CBaseObject* Item; };
static unsigned char* g_smear;
static void Smear() { unsigned char room[600]; g_smear = room; memset(room, 0xCC, sizeof room); if (g_smear[7] != 0xCC) ++g_wrong; }
static const void* g_lastMade;
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item(0) { ++g_made; g_lastMade = this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_gone; if (this != g_lastMade) ++g_wrong; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Item = item; }
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: CIntelligentPointer& operator=(const CIntelligentPointer& other); };
typedef CIntelligentPointer<CThing> TPointer;
template<> TPointer& TPointer::operator=(const TPointer& other) { g_order = g_order * 10 + 2; Item = other.Item; return *this; }
template<class T> class CPersistTraits { public: void TransferBinaryOut(CDataOutputStream& stream, T& value); void TransferBinaryIn(CMemoryDataInputStream& stream, T& value); T value; };
static const void *g_stream, *g_value; static CBaseObject* g_item; static int g_slot;
template<> void CPersistTraits<TPointer>::TransferBinaryOut(CDataOutputStream& stream, TPointer& v) { g_order = g_order * 10 + 3; g_stream = &stream; g_value = &v; if (value.Item) ++g_wrong; }
template<> void CPersistTraits<TPointer>::TransferBinaryIn(CMemoryDataInputStream& stream, TPointer& v) { g_order = g_order * 10 + 4; g_stream = &stream; g_value = &v; if (value.Item) ++g_wrong; }
template<> void CPersistContext_TransferableComponent<TPointer>::TransferOut(CPersistContext&, CCharString&) { g_slot = 1; }
template<> void CPersistContext_TransferableComponent<TPointer>::TransferIn(CPersistContext&, CStringParser&) { g_slot = 2; }
class CPersistContext {
public:
    template<class T> void Transfer(const char* name, T& value, const T& preset);
protected:
    void CheckCRC(const char* name);
    void TransferObjectSaveText(const char* name, CPersistContext_TransferableComponentGenericType& item);
    void TransferObjectLoadText(const char* name, CPersistContext_TransferableComponentGenericType& item);
};
static void Seen(CPersistContext& context, CPersistContext_TransferableComponentGenericType& item)
{
    g_value = ((CPersistContext_TransferableComponent<TPointer>&)item).Object; g_item = ((TPointer*)g_value)->Item;
    item.TransferOut(context, *(CCharString*)0x01234560); if (g_slot != 1) ++g_wrong;      // both slots of the wrapper's table
    item.TransferIn(context, *(CStringParser*)0x01234560); if (g_slot != 2) ++g_wrong;
}
void CPersistContext::CheckCRC(const char* name) { g_order = g_order * 10 + 1; g_name = name; }
void CPersistContext::TransferObjectSaveText(const char* name, CPersistContext_TransferableComponentGenericType& item) { g_order = g_order * 10 + 5; if (name != g_name) ++g_wrong; Seen(*this, item); }
void CPersistContext::TransferObjectLoadText(const char* name, CPersistContext_TransferableComponentGenericType& item) { g_order = g_order * 10 + 6; if (name != g_name) ++g_wrong; Seen(*this, item); }
static unsigned long g_context[16];
static bool Go(long mode, bool presets, TPointer& value, TPointer& preset, int order)
{
    static const char name[] = "Thing";
    for (int i = 0; i < 16; ++i) g_context[i] = 0x5A5A0000;
    g_context[5] = 0x5A5A0000 | (presets ? 1 : 0); g_context[6] = mode; g_context[9] = 0x111; g_context[10] = 0x222;
    value.Item = (CBaseObject*)0x10; preset.Item = (CBaseObject*)0x20; g_order = g_made = g_gone = 0; g_stream = g_value = 0; g_item = 0;
    Smear(); ((CPersistContext*)g_context)->Transfer(name, value, preset);
    return g_order == order && g_name == name && g_made == 1 && g_gone == 1 && preset.Item == (CBaseObject*)0x20 && g_wrong == 0;
}
#define CHECK(x) if (!(x)) { printf("006c9a10_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    TPointer value, preset;
    CHECK(Go(4, false, value, preset, 1) && value.Item == (CBaseObject*)0x20)
    CHECK(Go(3, true, value, preset, 13) && g_value == &value && g_stream == (void*)0x222 && value.Item == (CBaseObject*)0x10)
    CHECK(Go(2, true, value, preset, 14) && g_value == &value && g_stream == (void*)0x111 && value.Item == (CBaseObject*)0x10)
    CHECK(Go(1, true, value, preset, 15) && g_value == &value && g_item == (CBaseObject*)0x10)
    CHECK(Go(0, false, value, preset, 16) && g_value == &value && g_item == (CBaseObject*)0x10)
    CHECK(Go(0, true, value, preset, 126) && g_value == &value && g_item == (CBaseObject*)0x20)
    printf("006c9a10_TEST PASS\n");
    return 0;
}

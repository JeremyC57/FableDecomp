// CTCShopKeeper::CTCShopKeeper(CThing&) -- constructor: thing-component base, empty customer and shop pointers, three empty previous-customer slots, cleared customer index / shop-occupancy state / graphic / opinion flag, then the customer list emptied
// Leaf: ??0CTCShopKeeper@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCShopKeeper@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00798E70, 213 bytes (+ int3 padding), `ret 4`.
// Label correction: the catalog's "CEngineSubPrimitive2DClockSprite::Constructor" is propagated; the vtable stored is
//   0x0126C154 = CTCShopKeeper (rtti-vtables.tsv), and 0x00798E10 is CTCShopKeeper::EmptyCustomerList.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 / GetPItem
//   0x00A01B50 / SetPItem 0x00A01B90 / ~CBaseIntelligentPointer 0x00A01C10, malloc 0x00BFEA0E, EmptyCustomerList 0x00798E10.
//   Vtables: CIntelligentPointer<CThingCreatureBase> 0x0123E7D8, CIntelligentPointer<CThing> 0x01238C6C.
// Layout (retail; Ego_r.pdb with the 12-byte retail vector): Customer +0xc, Shop +0x14, PreviousCustomers +0x1c,
//   CustomerIndex +0x28, OtherPeopleInShop +0x2c, FrameLastCalcedOtherPeopleInShop +0x30, Graphic +0x34 (CEngineGraphic,
//   14 bytes, 2-byte packed), RepressedOpinions +0x42 (0x44 bytes).
// Shape: PreviousCustomers is the STLport `explicit vector(3)`: _Vector_base zeroes with an _STLP_alloc_proxy end pointer
//   (the `push 18h` between them), the allocation, then uninitialized_fill_n of a T() temporary (built after the allocation)
//   through the intelligent pointer's copy ctor (base ctor, vtable, `SetPItem(other.GetPItem())`), the temporary destroyed
//   by the base dtor (no user dtor on CIntelligentPointer); the scalars are init-list members.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#include "fable_compiler.h"
class CCharString; enum ETCInterfaceType;
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
inline void* operator new(unsigned int, void* where) { return where; }

class CThing;
class CThingCreatureBase;

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer() { }
    CIntelligentPointer(const CIntelligentPointer& other) : CBaseIntelligentPointer() { SetPItem(other.GetPItem()); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};

struct SCustomerAllocProxy {                           // STLport _STLP_alloc_proxy: the end-of-storage pointer
    CIntelligentPointer<CThingCreatureBase>* _M_data;
    SCustomerAllocProxy(CIntelligentPointer<CThingCreatureBase>* data) : _M_data(data) { }
};
struct CCustomerVector {                               // vector<CIntelligentPointer<CThingCreatureBase>> (12 bytes)
    CIntelligentPointer<CThingCreatureBase>* _M_start;
    CIntelligentPointer<CThingCreatureBase>* _M_finish;
    SCustomerAllocProxy                      _M_end_of_storage;
    static FABLE_FORCEINLINE CIntelligentPointer<CThingCreatureBase>* uninitialized_fill_n(
        CIntelligentPointer<CThingCreatureBase>* first, unsigned long n, const CIntelligentPointer<CThingCreatureBase>& value)
    {
        CIntelligentPointer<CThingCreatureBase>* cur = first;
        for (; n > 0; --n, ++cur)
            new (cur) CIntelligentPointer<CThingCreatureBase>(value);
        return cur;
    }
    FABLE_FORCEINLINE explicit CCustomerVector(unsigned long n)
        : _M_start(0), _M_finish(0), _M_end_of_storage(0)
    {
        _M_start = (CIntelligentPointer<CThingCreatureBase>*)malloc(n * sizeof(CIntelligentPointer<CThingCreatureBase>));
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + n;
        _M_finish = uninitialized_fill_n(_M_start, n, CIntelligentPointer<CThingCreatureBase>());
    }
};

#pragma pack(push, 2)
class CEngineGraphic { public:                                // Ego_r.pdb: 14 bytes (2-byte packed)
    unsigned long BankIndex;                           // +0x00
    float         AnimStep;                            // +0x04
    float         RenderSizeX;                         // +0x08
    bool          AdditiveAlpha;                       // +0x0c
    unsigned char Type;                                // +0x0d
    CEngineGraphic() : BankIndex(0), AnimStep(0.0f), RenderSizeX(0.0f), AdditiveAlpha(false), Type(0) { }
};
#pragma pack(pop)

class CTCShopKeeper : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnDie();
 public:                       // vtable 0x0126C154
    CIntelligentPointer<CThingCreatureBase> Customer;  // +0x0c
    CIntelligentPointer<CThing>             Shop;      // +0x14
    CCustomerVector                         PreviousCustomers;   // +0x1c
    long                                    CustomerIndex;       // +0x28
    bool                                    OtherPeopleInShop;   // +0x2c
    long                                    FrameLastCalcedOtherPeopleInShop;   // +0x30
    CEngineGraphic                          Graphic;   // +0x34
    bool                                    RepressedOpinions;   // +0x42
    void EmptyCustomerList();                          // 0x00798E10
    CTCShopKeeper(CThing& owner);
};

CTCShopKeeper::CTCShopKeeper(CThing& owner)
    : CTCBase(owner), PreviousCustomers(3), CustomerIndex(0), OtherPeopleInShop(false), FrameLastCalcedOtherPeopleInShop(0),
      RepressedOpinions(false)
{
    EmptyCustomerList();
}
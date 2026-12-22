// NUISystem::CSwappingStateComponent::GetDataFromDef() -- copy the def's swapping states (state id + time) into SwappingStates
// Leaf: ?GetDataFromDef@CSwappingStateComponent@NUISystem@@QAEXXZ
// B_SH_VECOVF_POD (2026-12-22): the vector is the shared STLport one, so the growth call binds the home by its name. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#define V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
struct CRefCounted {                               // reference count base at +4 of a def
    long Count;
    void DecRef() { --Count; }
    long GetRefCount() const { return Count; }
};
struct CSwappingStateComponentDef {
    virtual void v00();
    virtual void Destroy();                        // slot 1 (+0x04)
    CRefCounted   Ref;                             // +0x04
    unsigned char _pad08[0x1e0 - 0x08];
    std::vector<unsigned long> SwappingStates;          // +0x1e0
    std::vector<float>         SwappingTimes;           // +0x1ec
    unsigned char _pad1f8[0x200 - 0x1f8];
    bool          ExtraFlag;                       // +0x200 (sets FlagsSetTwo bit 3)
    void ReleaseTemporary() { Ref.DecRef(); if (Ref.GetRefCount() == 0) Destroy(); }
};
template <class T> class CDefPointer { public:
    T* Object;
    ~CDefPointer() { if (Object) Object->ReleaseTemporary(); }
    T* operator->() const { return Object; }
};
namespace NUISystem {
struct CComponentRoot { virtual ~CComponentRoot(); };
struct CInputListener { virtual void v00(); unsigned char _pad04[0x14 - 0x04]; };
class CComponent : public CComponentRoot, public CInputListener {
public:
    V16(a) V16(b) V16(c) V16(d) V16(e) V16(f) V4(g0) V4(g1) virtual void h0(); virtual void h1(); virtual void h2();
    virtual CDefPointer<CSwappingStateComponentDef> GetDef();   // slot 108 (+0x1b0) 0x00530EC0
    unsigned char _pad18[0x12e - 0x18];
    unsigned char FlagsSetTwo;                     // +0x12e
    unsigned char _pad12f[0x15c - 0x12f];
};
class CSwappingStateComponent : public CComponent {
public:
    std::vector<std::pair<unsigned long, float> > SwappingStates;   // +0x15c
    void GetDataFromDef();
};

void CSwappingStateComponent::GetDataFromDef()
{
    CDefPointer<CSwappingStateComponentDef> def = GetDef();
    if (def->ExtraFlag)
        FlagsSetTwo |= 8;
    for (unsigned long i = 0; i < def->SwappingStates.size(); ++i) {
        std::pair<unsigned long, float> state(def->SwappingStates[i], 0.0f);
        if (i < def->SwappingTimes.size())
            state.second = def->SwappingTimes[i];
        SwappingStates.push_back(state);
    }
}
}

// CTCSummonableCreature::`scalar deleting destructor'(unsigned int) -- destroy the intelligent pointer member, release the def pointer PDef (+0xC), run CTCBase's destructor, free when bit 0 of the flags is set
// Leaf: ??_GCTCSummonableCreature
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079C570, length 70 bytes. CTCSummonableCreature vtable 0x0126C41C slot 0.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10, the def's virtual slot 1 (`call [eax+4]`),
// CTCBase::~CTCBase @ 0x00686830 (stores the CTCBase vtable 0x0125BE0C), operator delete @ 0x00BFE9BC.
// Label correction: the manifest's "CThingHolySite::`vector_deleting_destructor'" is propagated; the vtable names the class.
// Layout: PDB CTCSummonableCreature (0x1C bytes) { PDef +0xC, HasBeenSummoned +0x10, Summoner +0x11 } -- the
// intelligent pointer is unaligned (`lea ecx,[esi+11h]`), so the derived class is `#pragma pack(1)` (CTCBase keeps its
// natural 12 bytes).
// engine/CTCBase.h models the vptr as a data word, which cannot carry the virtual destructor, so CTCBase is restated.
// Shape: CTCSummonableCreature declares a `__forceinline` virtual destructor (its vtable store follows the first `lea`); members die in
// reverse order: the CIntelligentPointer (compiler-generated destructor: no vtable reset, the base destructor out of
// line), then the def pointer's `__forceinline` release (`dec dword ptr [ecx+4] ; jne`, the clear inside the null
// test), then the out-of-line CTCBase destructor; a `new` factory pulls the vtable and the ??_G into the TU.
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing;

struct CRefCountedDef {
    virtual void v00();
    virtual void Destroy();                         // slot 1
    long m_refCount;                                // +0x04
};

template <class T> class CDefPointer { public:
    T* m_p;
    CDefPointer() : m_p(0) {}
    FABLE_FORCEINLINE ~CDefPointer()
    {
        T* p = m_p;
        if (p) {
            if (--p->m_refCount == 0)
                p->Destroy();
            m_p = 0;
        }
    }
};

struct CBaseIntelligentPointer {
    virtual void v00();
    void* PItem;                                    // +0x04
    CBaseIntelligentPointer();                      // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                     // 0x00A01C10
};

struct CIntelligentPointer : CBaseIntelligentPointer {
    virtual void v00();
};


#pragma pack(push, 1)
class CTCSummonableCreature : public CTCBase {
public:
    CTCSummonableCreature(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    FABLE_FORCEINLINE virtual ~CTCSummonableCreature() {}
    virtual bool HasFrameUpdate() const;
    virtual void OnDie();
 public:
    CDefPointer<CRefCountedDef> PDef;               // +0x0c CDefPointer<CSummonableCreatureDef const>
    bool                        HasBeenSummoned;    // +0x10
    CIntelligentPointer         Summoner;           // +0x11 CIntelligentPointer<CThingCreatureBase>
};
#pragma pack(pop)

CTCSummonableCreature* NewCTCSummonableCreature(CThing & a0)
{
    return new CTCSummonableCreature(a0);
}
// Leaf: ?Update@CEngineInternalPrimitiveGroup@@UAEXABVCEnginePrimitive@@K@Z
// CEngineInternalPrimitiveGroup::Update  @ 00bc64d0
// void __fastcall Update(CEngineInternalPrimitiveGroup*, CEnginePrimitive const&, unsigned long)

class CEnginePrimitive { public:
    int pad0;   // +0x0
    int pad4;   // +0x4
    int pad8;   // +0x8
    int fieldC; // +0xc
};

// sub-object living at CEngineInternalPrimitiveGroup+0x50; the callee 0xbc5e90 is
// a __fastcall member taking one int arg.
class CEnginePrimitiveHandle; namespace std { template <class> class allocator; template <class, class> class vector; template <> class vector<class CEnginePrimitiveHandle, class std::allocator<class CEnginePrimitiveHandle> > { public:
    void reserve(unsigned int v);  // 0xbc5e90 — real logic elsewhere
}; } typedef std::vector<class CEnginePrimitiveHandle, class std::allocator<class CEnginePrimitiveHandle> > CInner;

struct CEngineInternalPrimitiveGroup {
    char pad_0[0x4c];   // +0x04 .. +0x4f (the vptr takes +0x00)
    CInner inner;       // +0x50
    char pad_54[0x5c-0x54];
    unsigned long m_5c; // +0x5c

    virtual void Update(const CEnginePrimitive& prim, unsigned long a3);
};

void CEngineInternalPrimitiveGroup::Update(const CEnginePrimitive& prim, unsigned long a3)
{
    m_5c = a3;
    inner.reserve((unsigned int)(prim.fieldC));
}
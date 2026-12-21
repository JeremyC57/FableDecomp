// Retail 0x009b20b0: destroy helper for
// Leaf: ?DestroyCountedPairValue_004c34a0@DestPair@@QAEXXZ
// Name: DestroyCountedPairValue_004c34a0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (DestroyCountedPairValue) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token DestPair is a pre-existing stand-in, kept because renaming it would move other symbols.
// pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase>>.
// ecx = self; [self+4] holds a counted-pointer. On non-null: decrement
// the pointee's refcount at [p+4]; if it reaches zero, virtual-call
// vtable slot 1 (delete-this); then null the stored pointer.

class CAnimComponentBase
{ public:
    virtual void v0();          // slot 0
    virtual void Release();     // slot 1  ([vtable+4])
    int m_refCount;             // +4
};

struct DestPair
{
    int          m_first;       // +0  EAnimComponent
    CAnimComponentBase* m_ptr;  // +4  CIVCountedPointer payload

    void DestroyCountedPairValue_004c34a0();
};

void DestPair::DestroyCountedPairValue_004c34a0()
{
    CAnimComponentBase* p = m_ptr;
    if (p != 0)
    {
        if (--p->m_refCount == 0)
        {
            p->Release();
        }
        m_ptr = 0;
    }
}
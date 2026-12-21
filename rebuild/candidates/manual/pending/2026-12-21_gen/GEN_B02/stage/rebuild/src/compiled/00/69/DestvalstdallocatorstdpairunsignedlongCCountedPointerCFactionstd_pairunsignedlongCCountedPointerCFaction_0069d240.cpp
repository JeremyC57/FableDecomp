// Leaf: ?DestroyCountedPairValue_0069d240@@YIXPAUPair@@@Z
// Name: DestroyCountedPairValue_0069d240 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (DestroyCountedPairValue) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.

struct CtrlBlock {
    long refcount;      /* +0x0 */
    void (__fastcall* dtor)(void* self); /* +0x4 */
    void* obj;          /* +0x8 */
};

struct Pair {
    unsigned long first; /* +0x0 */
    void* dummy;         /* +0x4 */
    CtrlBlock* ctrl;     /* +0x8 : CCountedPointer control block */
};

void __fastcall DestroyCountedPairValue_0069d240(Pair* self)
{
    CtrlBlock* cb = self->ctrl;
    if (cb != 0) {
        --cb->refcount;
        cb = self->ctrl;
        if (cb->refcount == 0) {
            cb->dtor(cb->obj);
            operator delete(self->ctrl);
        }
    }
    self->dummy = 0;
    self->ctrl = 0;
}
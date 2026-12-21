// CTCCarryable::OnKill @ 0047c880  (51 bytes)
// Leaf: ?clear_00824eb0@@YIXPAVCTCCarryable@@@Z
// Name: clear_00824eb0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (clear) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Rb_tree::clear; later evidence replaces it.
//   The body is an instance of _Rb_tree<T>::clear (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00824fb0 agree_std _Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const,.
// __fastcall, void, modeled as __fastcall(this in ecx).
//
// Retail idiom:
//   esi = this
//   if (this->m4 != 0) {
//       this->Detach( this->m0->f4 );   // __fastcall, one int arg
//       this->m0->f8 = this->m0;        // reloads this->m0 each store
//       this->m0->f4 = 0;
//       this->m0->fc = this->m0;
//       this->m4 = 0;
//   }

struct CTCCarryableNode {
    void*        f0;   /* +0x0 */
    unsigned int f4;   /* +0x4 */
    void*        f8;   /* +0x8 */
    void*        fc;   /* +0xc */
};

class CTCCarryable { public:
    CTCCarryableNode* m0;   /* +0x0 */
    unsigned int      ParentThing;   /* +0x4 */
    void Detach_00824870(unsigned int a);   /* masked __fastcall callee */
};

void __fastcall clear_00824eb0(CTCCarryable* self)
{
    if (self->ParentThing != 0) {
        self->Detach_00824870(self->m0->f4);
        self->m0->f8 = self->m0;
        self->m0->f4 = 0;
        self->m0->fc = self->m0;
        self->ParentThing = 0;
    }
}
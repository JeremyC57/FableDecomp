// Leaf: ?resize_00618f80@@YIPAHPAXHH@Z
// Name: resize_00618f80 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (resize) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Vector_base::resize; later evidence replaces it.
//   The body is an instance of _Vector_base<T>::resize (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 006190c0 agree_std vector<class CTCInventoryMap::CUIRegionInfo, class std::allocator<c.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): PDB object order: egor:size:?_Lrotate@?$_Tree@V?$_Tmap_traits@JVCRegion@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@3@$0A@@.
// std::_Umove for vector<EWeaponClass>
// Retail 0x00a98600 __fastcall, ret 4 (one stack arg used)
typedef int EWeaponClass;

struct Iter8 { EWeaponClass* a; EWeaponClass* b; };

// callee 0xa98540: __fastcall(self_ecx; stack: first, Iter8* tmp) -> returns pointer.
// Modeled as __fastcall so self stays in ecx; two stack args pushed right-to-left.
extern EWeaponClass* __fastcall callee_a98540(void* self, int edx, int first, Iter8* tmp);

EWeaponClass* __fastcall resize_00618f80(void* self, int /*edx*/, int first)
{
    Iter8 tmp;
    tmp.a = 0;
    tmp.b = 0;
    return callee_a98540(self, first, first, &tmp);
}
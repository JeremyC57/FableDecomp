#pragma optimize("s",on)
// Leaf: ?dtor_004519c2@@YIXPAUCActiveFile@@@Z
// Name: dtor_004519c2 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=_List_base::~_List_base; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z was a shared catalog label, also
//   defined at 0x004405D0, 0x00440CB0, 0x00440D40, 0x00450DAB, 0x00451763, 0x004517A4 and 37 more. Callers resolve through the alias table: they keep their spelling (?MemberAt3C_dtor@@YIXPAX@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00451940 agree_std _Rb_tree<enum ETargetingType, struct std::pair<enum ETargetingType .
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): Dinkumware map proposal (never retail STLport) and no binder proves an STLport spelling: cheaper edit. Evidence seen: map 7eef ??1?$_Tree@V?$_Tmap_traits@JMU?$less@J@std@@V?$allocator@U?$pair@$$CBJM@std@@@2@$0A@@std@@ | pdb-set proposal ??1?$_Tree@V?$_Tmap_traits@JMU?$less@J@std@@V?$allocator@U?$pair@$$CBJM@std@@@2@ | map d1bd ??1?$_Tree@V?$_Tmap_traits@JMU?$less@J@std@@V?$allocator@U?$pair@$$CBJM@std@@@2@$0A@@std@.
struct CActiveFile { void* field0; };
extern void __fastcall CActiveFile_step(CActiveFile* self);
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

void __fastcall dtor_004519c2(CActiveFile* self)
{
    CActiveFile_step(self);
    void* p = self->field0;
    if (p) {
        free(p);
    }
}
// Leaf: ?ClearGlobalList_01229e60@@YIXXZ
// Name: ClearGlobalList_01229e60 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ClearGlobalList) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
// CEnginePrimitiveManagerStaticMeshesBase::RenderMeshPrimitiveBlocks @ 0x01229E60 (retail, 27 bytes; catalog name propagated, not this body's identity).
// True shape: the compiler-generated at-exit destructor of a static STLport list at 0x013BAEFC:
// the inline ~list() clears the nodes (out-of-line clear @ 0x004B8050) and frees the sentinel node with
// free (MSVCR71 thunk 0x00BFEA14; STLport's node allocator is malloc/free). The list object and its one
// word (the sentinel pointer) are the same address, so one global models both reads. __fastcall, no args.
struct CRetailList_004b8050 {                    // STLport list (one word: the sentinel node); clear @ 0x004B8050 (label clear_CRetailList_004b8050)
    void* _M_node;                          // +0x0 sentinel node
    void clear();                           // 0x004B8050
};
extern CRetailList_004b8050 g_List_013baefc;             // 0x013BAEFC
extern "C" void __cdecl free(void* block);   // MSVCR71 import thunk 0x00BFEA14
void __fastcall ClearGlobalList_01229e60()
{
    g_List_013baefc.clear();
    if (g_List_013baefc._M_node != 0)
        free(g_List_013baefc._M_node);
}

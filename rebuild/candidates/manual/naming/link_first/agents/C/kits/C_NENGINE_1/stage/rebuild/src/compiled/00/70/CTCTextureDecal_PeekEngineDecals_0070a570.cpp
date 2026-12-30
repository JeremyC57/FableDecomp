// CTCTextureDecal::PeekEngineDecals() -- when dirty, rebuild the engine decal list: one engine decal per decalled texture (map keyed by texture), its overlaid blends in decal order
// Leaf: ?PeekEngineDecals@CTCTextureDecal@@QAEABV?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070A570, 518 bytes, __fastcall, `ret`, returns const vector<CEngineTextureDecal>&.
// PDB: ?PeekEngineDecals@CTCTextureDecal@@QAEABV?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@XZ
//   (Ego_r 0x006813E0); catalog "CEngineInternalPrimitive_RebuildDecals" was descriptive.
// Callees: vector<CEngineTextureDecal>::erase(first, last) 0x0070B150 (clear()), malloc 0x00BFEA0E (the map header),
//   map<long, CEngineTextureDecal>::find 0x0070A860, vector<CCompositeBlendDesc>::push_back 0x006CB010 (x2),
//   vector<CCompositeBlendDesc>(const vector&) 0x005BB346 (x2; catalog "std::vector::operator="), map insert_unique
//   0x0070AFE0, vector<CEngineTextureDecal>::_M_insert_overflow 0x0070B240, the tree _M_erase 0x0070ADB0 (catalog
//   "LTextTreeWalkThrough::BuildTreeArray"), free 0x00BFEA14.
// Layout (retail STLport): Decals list +0x0C (4-byte node pointer; CEntry {EntryID, TextureID, DecalDesc} at node +8),
//   EngineDecals +0x10 (12 bytes), CurrentAllocEntryID +0x1C, Dirty +0x20; CEngineTextureDecal 20 bytes
//   {OriginalTextureIndex, DecalID, vector<CCompositeBlendDesc> OverlaidBlends}; map node value at +0x10.
// Shape: if Dirty: clear(), a local map<long, CEngineTextureDecal> (its _Rb_tree_base allocates the header before the
//   derived _M_node_count(0): retail's `[hdr]=0 ; call malloc ; [hdr]=eax ; [count]=0`), per decal find then either a new
//   decal (texture, id 0) inserted as value_type(texture, decal) or push_back onto the found blends; then push_back
//   every map value (inline STLport push_back; the tree increment is the static `_Rb_global<bool>::_M_increment(node)`
//   on a node copy, retail's `mov eax,esi`), Dirty = false before the map dies (clear() + free header); return the
//   vector. The blend vector's copy/push_back are out-of-line COMDATs, declared only (as the landed 0x0070B240 does);
//   erase, _M_insert_overflow, insert_unique, the tree _M_erase and find are declared only as well (called in Fable.exe).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL   // _Rb_tree::find is a member template (owner decision D1), called: 0x0070A860
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY        // 0x005BB346
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY    // 0x0070B240
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE // 0x0070B150
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY // 0x0070AFE0
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY        // 0x0070ADB0
#define FABLE_RETAIL_CENGINETEXTUREDECAL_ORIGINAL_CTORS_PASS26
#define FABLE_RETAIL_CTCTEXTUREDECAL
#define FABLE_RETAIL_CTCTEXTUREDECAL_PEEKENGINEDECALS
#include "stlport/fable_map.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CTCTextureDecal.h"

// Expanded in PeekEngineDecals; a constructor of its own in FableWin.pdb (original_texture, decal_id).
inline CEngineTextureDecal::CEngineTextureDecal(long original_texture, long decal_id)
    : OriginalTextureIndex(original_texture), DecalID(decal_id)
{
}

typedef std::_Rb_tree<long, std::pair<const long, CEngineTextureDecal>, std::_Select1st<std::pair<const long, CEngineTextureDecal> >, std::less<long>, std::allocator<std::pair<const long, CEngineTextureDecal> > > CEngineTextureDecalTree;
extern template void std::vector<CCompositeBlendDesc>::push_back(const CCompositeBlendDesc&);   // 0x006CB010

const std::vector<CEngineTextureDecal>& CTCTextureDecal::PeekEngineDecals()
{
    if (Dirty) {
        EngineDecals.clear();
        std::map<long, CEngineTextureDecal> texture_to_decal_map;
        for (std::list<CEntry>::iterator decal_it = Decals.begin(); decal_it != Decals.end(); ++decal_it) {
            std::map<long, CEngineTextureDecal>::iterator engine_decal_it = texture_to_decal_map.find(decal_it->OriginalTextureIndex);
            if (engine_decal_it == texture_to_decal_map.end()) {
                CEngineTextureDecal engine_decal(decal_it->OriginalTextureIndex, 0);
                engine_decal.OverlaidBlends.push_back(decal_it->Blend);
                texture_to_decal_map.insert(std::map<long, CEngineTextureDecal>::value_type(decal_it->OriginalTextureIndex, engine_decal));
            }
            else
                engine_decal_it->second.OverlaidBlends.push_back(decal_it->Blend);
        }
        for (std::map<long, CEngineTextureDecal>::iterator engine_decal_it = texture_to_decal_map.begin(); engine_decal_it != texture_to_decal_map.end(); ++engine_decal_it)
            EngineDecals.push_back(engine_decal_it->second);
        Dirty = false;
    }
    return EngineDecals;
}

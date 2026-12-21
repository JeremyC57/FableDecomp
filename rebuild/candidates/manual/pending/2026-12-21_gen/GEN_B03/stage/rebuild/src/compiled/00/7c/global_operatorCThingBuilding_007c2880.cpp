// Leaf: ?Equal_007c2880@@YI_NPAUCIntelligentPointer@@0@Z
// Name: Equal_007c2880 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Equal) says what the body does. descriptive_names.tsv basis generated:link-only:template=operator==<CIntelligentPointer>; later evidence replaces it.
//   The body is an instance of the function template operator==(CIntelligentPointer<T>, CIntelligentPointer<T>) (masked bytes and callees equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 007c2930 split_pdb_multi CIntelligentPointer<CThing const>::CIntelligentPointer (after only).
class CThingBuilding;

struct CIntelligentPointer {
    CThingBuilding* p;
};

// callee at 0xa01b50: CIntelligentPointer<CThingBuilding>::Get / dereference
class CBaseObject;
class CBaseIntelligentPointer { public:
    CBaseObject* GetPItem() const;   // 0x00A01B50 (Ego_r.pdb ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ)
};

bool __fastcall Equal_007c2880(CIntelligentPointer* a, CIntelligentPointer* b)
{
    return ((CBaseIntelligentPointer*)a)->GetPItem() == ((CBaseIntelligentPointer*)b)->GetPItem();
}
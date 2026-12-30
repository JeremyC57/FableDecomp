// Leaf: ?GetCellBoundingBox@CEngineSceneGrid@@QAE_NAAVC3DBoundingBox@@KK@Z
// CEngineSceneGrid::GetCellBoundingBox @ 0x00b92d10
// bool __fastcall (CEngineSceneGrid*, C3DBoundingBox*, ulong, ulong)
// Forwards to a helper (0xb919c0) passing bbox, &b(out-slot), a, b.
// Naming (NF491 sr491): self ?GetCellBoundingBox@CEngineSceneGrid@@QAE_NPAVC3DBoundingBox@@KK@Z -> ?GetCellBoundingBox@CEngineSceneGrid@@QAE_NAAVC3DBoundingBox@@KK@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class C3DBoundingBox;

class CEngineSceneGrid
{ public:
    // helper method the game forwards to (0x00b919c0), __fastcall
    bool GetCellBoundingBoxAndDrawDistance(C3DBoundingBox& bbox, float& max_draw_dist,
                         unsigned long a, unsigned long b);

    bool GetCellBoundingBox(C3DBoundingBox& bbox, unsigned long a, unsigned long b);
};

bool CEngineSceneGrid::GetCellBoundingBox(C3DBoundingBox& bbox,
                                          unsigned long a, unsigned long b)
{
    { float max_draw_dist; return GetCellBoundingBoxAndDrawDistance(bbox, max_draw_dist, a, b); }
}
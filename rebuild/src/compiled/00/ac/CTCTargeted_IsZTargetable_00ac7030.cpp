namespace QuadricOptimiserInternals {
class COptimisedFace { public:
    int a; // +0 VertexIndices[0]
    int b; // +4 VertexIndices[1]
    int c; // +8 VertexIndices[2]
    bool IsDegenerate() const;
};
}

bool QuadricOptimiserInternals::COptimisedFace::IsDegenerate() const
{
    int bb = b;
    bool r = (a == bb) || (bb == c) || (c == a);
    return r;
}
// Naming (NF494, 2026-11-29): self ?IsZTargetable@CTCTargeted@@QAE_NXZ (0x007EA290 owns it) -> ?IsDegenerate@COptimisedFace@QuadricOptimiserInternals@@QBE_NXZ (both PDB sets; extent IN lib_3d_quadric_optimiser_internals core, bracket IN CQuadric::operator*= .. CQuadric::Initialise, size 26 = Ego_r 26; the body tests the three VertexIndices (+0 / +4 / +8, Ego_r COptimisedFace layout) for any equal pair).

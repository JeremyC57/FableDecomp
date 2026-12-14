// CPhysicsMesh::GenerateLineListFromBaseline(float base_line_z, CArray<C2DLineF>& line_list, CArray<long>& used_face_list) const -- the
// inline body: the navigation lines where the plane z = (the face centroid z nearest base_line_z) cuts the mesh's faces. Ego_r.pdb / FableWin.pdb
// ?GenerateLineListFromBaseline@CPhysicsMesh@@ABEXMAAV?$CArray@VC2DLineF@@@@AAV?$CArray@J@@@Z; retail 0x00A73E50 is its out-of-line copy.
// Users (route R-LNK2005-HEADER, pass 33 rows kit g13, 2026-12-14): the owner row 0x00A73E50 and the Codex pass 33 row 0x00A74180
// CPhysicsMesh::CalculateLayeredNavigationLineInfo, which expands it and emits the copy (its row-local copy of this text moved here;
// declared only, that row grades DIFFER(440v472), pass 33 RECONCILE).
// Include after engine/CPhysicsMesh.h, CPlane.h, C2DLineF.h, GFAngles.h and fable_assert.h, with the user's FABLE_RETAIL_* configuration.
#ifndef FABLE_ENGINE_CPHYSICSMESHGENERATELINELISTFROMBASELINE_H
#define FABLE_ENGINE_CPHYSICSMESHGENERATELINELISTFROMBASELINE_H

inline void CPhysicsMesh::GenerateLineListFromBaseline(float base_line_z,
    CArray<C2DLineF>& line_list, CArray<long>& used_face_list) const
{
    long no_triangles = TotalFaceIndices.size();
    float best_diff = 1e10f;
    float best_base_line_z = 0.0f;
    for (long c1 = 0; c1 < no_triangles; ++c1) {
        long index_a = TotalFaceIndices[c1].GetA();
        long index_b = TotalFaceIndices[c1].GetB();
        long index_c = TotalFaceIndices[c1].GetC();
        float triangle_z = (TotalPoints[index_a].Z + TotalPoints[index_b].Z + TotalPoints[index_c].Z) * 0.3333333f;
        float current_diff = (float)fabs(triangle_z - base_line_z);
        if (current_diff < best_diff) {
            best_diff = current_diff;
            best_base_line_z = triangle_z;
        }
    }
    FABLE_RETAIL_ASSERT(best_diff != 1e10f);
    long no_lines_found = 0;
    for (long c1 = 0; c1 < no_triangles; ++c1) {
        long sign_za = GFGetSign(TotalPoints[TotalFaceIndices[c1].GetA()].Z - best_base_line_z);
        long sign_zb = GFGetSign(TotalPoints[TotalFaceIndices[c1].GetB()].Z - best_base_line_z);
        long sign_zc = GFGetSign(TotalPoints[TotalFaceIndices[c1].GetC()].Z - best_base_line_z);
        if ((sign_za == 1 && sign_zb == 1 && sign_zc == -1) ||
            (sign_za == 1 && sign_zb == -1 && sign_zc == 1) ||
            (sign_za == -1 && sign_zb == 1 && sign_zc == 1) ||
            (sign_za == -1 && sign_zb == -1 && sign_zc == 1) ||
            (sign_za == -1 && sign_zb == 1 && sign_zc == -1) ||
            (sign_za == 1 && sign_zb == -1 && sign_zc == -1)) {
            C3DVector intersection1, intersection2;
            CPlane plane(C3DVector(0.0f, 0.0f, 1.0f), best_base_line_z);
            if (plane.GetIntersectionWithTriangle(TotalPoints[TotalFaceIndices[c1].GetA()],
                    TotalPoints[TotalFaceIndices[c1].GetB()], TotalPoints[TotalFaceIndices[c1].GetC()],
                    intersection1, intersection2)) {
                used_face_list.push_back(c1);
                ++no_lines_found;
                line_list.push_back(C2DLineF(intersection1, intersection2));
            } else {
                C3DVector tri_a = TotalPoints[TotalFaceIndices[c1].GetA()];
                C3DVector tri_b = TotalPoints[TotalFaceIndices[c1].GetB()];
                C3DVector tri_c = TotalPoints[TotalFaceIndices[c1].GetC()];
                FABLE_RETAIL_ASSERT(false);
            }
        }
    }
    line_list.DeallocateUnusedMemory();
}

#endif // FABLE_ENGINE_CPHYSICSMESHGENERATELINELISTFROMBASELINE_H

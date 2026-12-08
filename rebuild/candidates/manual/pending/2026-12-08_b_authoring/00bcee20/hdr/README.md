# Header overlay for row 0x00BCEE20 (b1208 run 20, B12B) -- row not matched yet
Copy of the current rebuild/include/engine/CEngineInternalPrimitiveAnimatedMesh.h with one add-only section (0 lines removed).

| Header | Opt-in macro | What it adds | Evidence |
|---|---|---|---|
| engine/CEngineInternalPrimitiveAnimatedMesh.h | `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_GETBOUNDINGBOXWORLDSPACE` | `virtual bool GetBoundingBoxWorldSpace(C3DBoundingBox& bbox);` (0x00BCEE20), the override of the base virtual, after CalcInterpolatedObjectTransform. Declaration only; no layout change. | Ego_r.pdb / FableWin.pdb ?GetBoundingBoxWorldSpace@CEngineInternalPrimitiveAnimatedMesh@@UAE_NAAVC3DBoundingBox@@@Z (FableWin 0x02E784F0, Engine_Primitive_Manager_Animated_Meshes.obj locals this, bbox, radius, object_transform, center). |

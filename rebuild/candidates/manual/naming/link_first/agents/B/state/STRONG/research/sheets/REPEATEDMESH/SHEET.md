# REPEATEDMESH: CEnginePrimitiveManagerRepeatedStaticMeshes: AddRepeatedStaticMesh, UpdateRepeatedStaticMesh and the namespaced CAddMeshDesc

## Names
- 00b31fe0 ?UpdateRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z. Ego_r and FableWin have all five (009d2950/02da7ca0, 00a513c0/02ecf4d0, 009d3540/02da7c50, 00a529e0/02ecf2b0, 00aab060/02edd4e0). CreatePrimitive is in no PDB: the function 00b32f70 forwards to is the manager's AddRepeatedStaticMesh. Only 00b31fe0 is in the 586 list: claim the rest.
- 00b991d0 ?UpdateRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z. Ego_r and FableWin have all five (009d2950/02da7ca0, 00a513c0/02ecf4d0, 009d3540/02da7c50, 00a529e0/02ecf2b0, 00aab060/02edd4e0). CreatePrimitive is in no PDB: the function 00b32f70 forwards to is the manager's AddRepeatedStaticMesh. Only 00b31fe0 is in the 586 list: claim the rest.
- 00b32f70 ?AddRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z. Ego_r and FableWin have all five (009d2950/02da7ca0, 00a513c0/02ecf4d0, 009d3540/02da7c50, 00a529e0/02ecf2b0, 00aab060/02edd4e0). CreatePrimitive is in no PDB: the function 00b32f70 forwards to is the manager's AddRepeatedStaticMesh. Only 00b31fe0 is in the 586 list: claim the rest.
- 00b9ab30 ?AddRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z. Ego_r and FableWin have all five (009d2950/02da7ca0, 00a513c0/02ecf4d0, 009d3540/02da7c50, 00a529e0/02ecf2b0, 00aab060/02edd4e0). CreatePrimitive is in no PDB: the function 00b32f70 forwards to is the manager's AddRepeatedStaticMesh. Only 00b31fe0 is in the 586 list: claim the rest.
- 00bf9bc0 ?SetupPrimitiveDesc@CLocalDetailPrimitiveRepeatedMesh@@AAE?AUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@XZ. Ego_r and FableWin have all five (009d2950/02da7ca0, 00a513c0/02ecf4d0, 009d3540/02da7c50, 00a529e0/02ecf2b0, 00aab060/02edd4e0). CreatePrimitive is in no PDB: the function 00b32f70 forwards to is the manager's AddRepeatedStaticMesh. Only 00b31fe0 is in the 586 list: claim the rest.

## Rows to edit (7; symbols and opt-ins: rows.tsv)
- 00b31fe0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REPEATEDMESH/src/00b31fe0.cpp): port to engine/CEnginePrimitiveRenderer.h, text of landed 00b32000; new self.
- 00b991d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REPEATEDMESH/src/00b991d0.cpp): drop the derived _Methods class: the header class declares the member (new opt-in); new self.
- 00b32f70 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REPEATEDMESH/src/00b32f70.cpp): names only: CAddMeshDesc in its namespace, the callee AddRepeatedStaticMesh; new self.
- 00b9ab30 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REPEATEDMESH/src/00b9ab30.cpp): names only: CEnginePrimitiveHandleNative -> class CEnginePrimitiveHandle, namespaced CAddMeshDesc, both members from the header opt-in, the +4 context read becomes a cast on this; new self.
- 00bf9bc0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REPEATEDMESH/src/00bf9bc0.cpp): names only: RepeatedMeshView -> class CLocalDetailPrimitiveRepeatedMesh, namespaced CAddMeshDesc, private member; new self.
- 00bf9cc0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REPEATEDMESH/src/00bf9cc0.cpp): namespaced CAddMeshDesc; the renderer call goes to the header class; SetupPrimitiveDesc private.
- 00bfaba0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REPEATEDMESH/src/00bfaba0.cpp): the same.

## Settled: do not decide again
- The handle passed to UpdateRepeatedStaticMesh is const& in the PDBs; the callers pass an lvalue, so the bytes stay.
- GPPrimitiveRenderer is already typed CEnginePrimitiveRenderer*; the CLocalDetailRenderer view keeps only its ZSprite member (00b32ff0, another row).
- The repeated-ZSprite twins (00baba70 CreatePrimitive -> AddRepeatedZSprite, 00b32ff0) have the same fault; not in my list.

## Read or inferred
- Read: all seven sources, the two headers, PDB names.
- Inferred: nothing about shape; only names and one cast change.

STATUS: READY TO TRY (compile 00b9ab30, 00bf9cc0, 00bfaba0)

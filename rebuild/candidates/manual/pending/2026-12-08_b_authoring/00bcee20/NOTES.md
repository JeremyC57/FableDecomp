# 0x00BCEE20 CEngineInternalPrimitiveAnimatedMesh::GetBoundingBoxWorldSpace -- working, best DIFFER(351v351), 11 grades (b1208 run 20, B12B)
- Best: v/a14.cpp (also differ/00bcee20_b1208_best.cpp); a12 / a13 / a17 are the same bytes. Overlay: hdr/ (README.md).
- Source shape = FableWin 0x02E784F0 statement for statement (ASSERT(MeshInfo) compiled out; center = MeshInfo->GetBoundingSphere().GetCenter();
  CMatrix3x4 object_transform; CalcInterpolatedObjectTransform(object_transform, GetCurrentInterpolate(), true); TransformPoint(center);
  radius = GPPrimitiveRenderer->GetBoundingRadiusAnimated(*MeshInfo, Scale); bbox.SetCenterDiag(center, C3DVector(radius,radius,radius))).
  GetBoundingRadiusAnimated is the landed 0x00BD71B0 row's in-row inline body (FableWin 0x02E78480: Radius + GetCenter().GetMagnitude()).
- Defines: the landed 0x00BD2A90 sibling's set + CURRENTINTERPOLATE, C3DMESHINFO_BOUNDINGBOX/_BOUNDINGSPHERE, C3DBOUNDINGSPHERE(_CENTER_VALUE),
  C3DBOUNDINGBOX_SETCENTERDIAG (FORCEINLINE needed: plain inline is called out of line, a10 268v351), CENGINEPRIMITIVERENDERER +
  SHAREDDATA_RENDERSETTINGS / _SILHOUETTES (BoundingRadiusFix +0x23C), CMATRIX3X4_TRANSFORMPOINT_ZYX_SUMS (default 349v351: pop esi early).
- Residue (351v351, all x87 ops identical): in SetCenterDiag's MinCoord = center - diagonal, retail does `fstp [esp+8] ; mov ecx,[esp+8] ;
  fld [esp+4]` where we do `fstp [esp+8] ; fld [esp+4] ; mov ecx,[esp+8]`, and retail's `add eax,0Ch` (&MaxCoord) comes right after the
  min.X store, ours after min.Y's fsub. Integer-op scheduling only.
- Tried without effect or worse: ASSERT(MeshInfo) dead arm (a11 = a7), C3DVector ORIGINAL_COMPONENT_CTOR / ORIGINAL_COPY_FORMAL (same bytes),
  INITIALISE_SUB/ADD (a8 370v351), SUB/ADD_NAMED_RESULT (a15 371, a16 361), TRANSFORMPOINT_ZXY_LOCALS (a17 = a12).
- Next ideas: the C3DVector subtract/add grouping variants (fitted, X/XY group), a FableWin-faithful radius / diagonal spelling, or the
  shapes of the not-yet-landed 0x00A2F740 (the other SetCenterDiag user) once it matches.

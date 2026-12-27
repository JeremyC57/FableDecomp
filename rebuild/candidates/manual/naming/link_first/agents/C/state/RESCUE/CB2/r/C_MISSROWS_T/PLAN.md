Missing rows, none is called in Fable.exe (no reference), names from the PDBs:
00a4c1d0 ?SetAllocationCapacity@C3DAnimation2@@QAEXK@Z  (Ego_r Ego_d)  file of 00a4c1c0
00a4c1e0 ?GetAllocationSize@C3DAnimation2@@QBEKXZ  (Ego_r Ego_d)  file of 00a4c1c0
00a5c6b0 ??0CMemoryBlock@CSimpleMemoryPool@@QAE@PAEK@Z (all three)  file of 00a5c570
00a5c700 ?Free@CSimpleMemoryPool@@QAEXPAX@Z (all three)  file of 00a5c570
0067f590 ??0CPhysicalPrimitiveBase@NHitLocations@@QAE@XZ (FableWin Ego_d)
0067f5a0 ??0CPhysicalPrimitiveMesh@NHitLocations@@QAE@XZ (FableWin Ego_d)
0067f6d0 ??0CPhysicalPrimitiveSphere@NHitLocations@@QAE@XZ (FableWin Ego_d)
0067f730 ??0CPhysicalPrimitiveCylinder@NHitLocations@@QAE@XZ (FableWin Ego_d)
00761b90 ??0CSubdivisionTriangle@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z (all three)
00af1d70 std::copy<CParticleEmitterInfo*>  00af1e50 vector erase(first,last)  00af1fd0 vector clear
Measured with raw.py against Fable.exe, 2026-12-27, tree wt_cb2_h (10fda43a34):
EQUAL as copies that HEAD's texts already hold: 00a5c6b0 00a5c700 (file 00a5c570), 00761b90 (file 00761bd0), 0067f590 0067f6d0 (0067fdb0), 0067f730 (0067fdd0), 0067f5a0 (0067f790).
EQUAL with two new declarations in engine/C3DAnimation2.h and two bodies in the file of 00a4c1c0 (e/00a4c1c0.cpp, inc/): 00a4c1d0 00a4c1e0.
00af1d70 EQUAL: e/00af1d70.cpp own file, switch FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE; 00af1e50 00af1fd0 EQUAL in file 00af15b0

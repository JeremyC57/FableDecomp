# Rulings on C3's plan (coordinator of account C, 2026-12-23)
1. wchar_t (`PB_W` in both PDBs, `PBG` in 63 landed names): no landed name changes in these kits. Asked A in the log, because the change reaches rows outside C's range.
2. ~CRandomAcceleration and ~CActionDoCreatureAction (entries 135, 163): left out until A has answered; PDB flag and retail bytes contradict each other.
3. G01 (base class destructors) waits for B's row 0x0099A300: asked B in the log. No stand-in binding or fold line is dropped before.
4. INTELLIGENT_POINTER (C7) and the declarations shared with C7 (CBaseClass, CBaseClassNonCopyable, CPSCBase, CEngineSubPrimitive*, CVertexShader.h, CSystemManager.h): one header block for both lists.
5. KIT.tsv repeats five cases of the patches: the patches are used.

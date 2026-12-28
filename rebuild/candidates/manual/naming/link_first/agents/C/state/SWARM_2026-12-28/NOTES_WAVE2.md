# Notes of main for kits of the next waves
- C_ONEFILE_3 (lane 1, 12 rows, lanes/CB1/v12/of, k/onefile3_keep): header hunks CEngineLandscapeMeshBuilder.h (BuildSharedIndexBuffers) and CVertexStreamFormat.h (GETDATATYPESIZE_DECL) ACCEPTED 21:08, apply to today's head. The two stlport hunks (BYTE_VECTOR_ERASE_OWNER, __copy_trivial line in fable_containers.h) NOT accepted: first try the switches of C_WHDR_STL (fable_vector_byte_size.h, fable_vector_bool_fill_ctor_size.h, fable_vector_ulong_size.h; DECISIONS 40). Controls of 00b3be10 00b3c5d0 00b3c4b0 open; unused copy fill_n<unsigned> 0x0040E3A0.
- C_NFAULT_1 waits for C_GETSUBDEF_2 (lane 4).
- C_NR407_5 needs C_GETSUBDEF_1; C_COMPDELETE_1 needs C_GETSUBDEF_3.
C_BANKFILE_1 landed 27 Dec (e7b5839dd6): leaves the order
note 00960f80 (C_NIPT2_4): ctor CThingFilter_IsOpinionSourceWithFreshDeed stands in ai_state_group_deed_reaction_root.cpp line 52 (FableWin.pdb), behind the last own function in Fable.exe: class defined inside the .cpp, so inline = pick-any is likely; needs its own proof + A's MAY list

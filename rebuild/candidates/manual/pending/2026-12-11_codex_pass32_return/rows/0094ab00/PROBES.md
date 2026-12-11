# 0094AB00 CAIStateGroup_GoToPub::Update

VC7.1 RTM /O2 /Oy produces the 2,067-byte retail body. The object contains 637 instructions and 100 relocation fields. All 92 code and named-data fields agree with the reconstruction catalog. The eight literal fields point to the identical string or floating-point data in the retail image. Applying these bindings reproduces every byte. PRIMARY_OPERANDS.tsv identifies each site.

FableWin Update at 02BBC370 pushes two zero arguments for the original GetSeat. Ego_r identifies Update at 0096EE80 and GetSeat at 0096BF70 in ai_state_group_go_to_pub.obj. Retail expands the unscripted GetSeat path at the beginning of Update. The definition here shares the original GetSeat source used for retail 009482A0. VC7.1 expands list insertion, the table-component search, intelligent-pointer acquisition and destruction, and the random seed update with ordinary optimization. The original helper parameter names are table and text. The named tankard temporary in the scripted path preserves the existing helper port's documented lifetime.

FableWin creates the CCharString from the animation name at 02BBCE9B, calls GetCreature at 02BBCEB5, and binds the resulting action to a reference at 02BBCED0. The Ego_d type record 0002304C resolves that reference to const CCreatureActionBase&. Passing the literal to the action constructor via implicit CCharString conversion reproduces the retail evaluation order. Explicitly constructing the temporary yields 2,063 bytes. The scoped original local names are in PDB_LOCALS.txt.

The final ret is at 0094B312. Thirteen INT3 bytes precede the independent 0094B320 body, mov eax,ecx followed by ret. The packet interval includes that body and its padding. BOUNDARY.tsv records the consecutive native bytes.

Only the primary and operand checks were performed for this checkpoint. Selectable owners, callers, behavior and linker verification remain open.

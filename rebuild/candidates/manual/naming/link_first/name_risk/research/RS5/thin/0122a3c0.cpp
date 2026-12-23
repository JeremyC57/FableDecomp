// dynamic atexit destructor of GET_UP_FROM_FLOOR_ANIM_NAME -- destroys the static GET_UP_FROM_FLOOR_ANIM_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E5
// Unit: Option S thin row of 0x009397E0, whose file defines the variable and holds this function; it has no code of its own (RS5, 2026-12-23).
// Retail: Fable.exe @ 0x0122A3C0, 10 bytes: b9 f0 b6 3b 01 e9 16 47 77 ff (the `_$E2` the initializer row 0x01221B40 registers with _atexit).
// Name: no PDB atexit proc found for GET_UP_FROM_FLOOR_ANIM_NAME; the row keeps its oracle name.
//   The static: ?GET_UP_FROM_FLOOR_ANIM_NAME@?A0x249bf4bc@@3VCCharString@@A (0x013BB6F0), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01221B40's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a3c0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bb6f0@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/00/93/CAIStateGroupSitRoundCampfire_OnReplace_009397e0.cpp"

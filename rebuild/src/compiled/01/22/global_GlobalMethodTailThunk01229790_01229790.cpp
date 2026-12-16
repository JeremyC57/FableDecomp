// `dynamic atexit destructor for 'SECONDARY_STRIKE_EVENT_BEGIN_LEGACY'' -- destroys the static SECONDARY_STRIKE_EVENT_BEGIN_LEGACY at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229790, 10 bytes: b9 80 ac 3b 01 e9 46 53 77 ff (the `_$E2` the initializer row 0x0121E880 registers with _atexit).
// Name: Ego_r.pdb release\external_name_definitions.obj proc 73 / FableWin.pdb debug\external_name_definitions.obj proc 73: `dynamic atexit destructor for 'SECONDARY_STRIKE_EVENT_BEGIN_LEGACY'' (two PDBs; the objects agree).
//   The static: ?SECONDARY_STRIKE_EVENT_BEGIN_LEGACY@@3VCCharString@@B (0x013BAC80), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121E880's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229790@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bac80@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_SECONDARYSTRIKEEVENTBEGINLEGACY_0121e880.cpp"

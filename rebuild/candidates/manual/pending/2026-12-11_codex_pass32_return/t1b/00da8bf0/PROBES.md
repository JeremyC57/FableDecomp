# Advanced minion spawner

Both original PDBs name the private virtual Main in register_scripts.obj. Landed Alloc 00DA60A0 creates the 0x1C-byte entity and loads table 012D75F0. Slot 1 at 012D75F4 is the only static reference. Slot 2 is inherited CEntityScriptBase::Init at 00CDEBB0. Native RET is at 00DA9196, followed by nine INT3 bytes before CMapKeeper::Main at 00DA91A0. The row does not emit the owner’s table.

The raw original type record gives protected ParentClass by lvalue reference and PMasterData by pointer. FableWin class 0x11B2F and field list 0x11B2E agree with the native offsets +0x14/+0x18. The original procedure lists the vector SpawnPoints, TRetVoid _Fail_Val and two distinct signed long i variables. Both source loops include the script generator’s constant guard. The first editor block at +0x15C..+0x165 jumps over its loop on the false arm. The second repeats that control flow at +0x4FD..+0x506.

* Rebuilding the old draft with the missing class restored yielded 1546/1447. Its loop-one cleanup unnecessarily expanded the vector destructor and consumed the register retail kept for zero.
* Restoring the original Game reference, two signed indices, SpawnPoints and _Fail_Val alone left the same 1546.
* Restoring just the first generated loop gave 1479. Restoring just the second gave 1546.
* Restoring both guards gave 1447 on the ordinary VC7.1 RTM flags. The alternate equivalent true conditional also compiled to 1447. The selected if/else form matches both debug branches and has same-script precedents.
* NewScriptFrame is invoked while the distance or active-minion check blocks the operation. Both waves test the per-marker data and the live cap again, create a summon effect, pause 0.1 seconds, then create a named minion. All 55 relocated operands were checked. Five mapped inline copies match and there are no emitted vtables.
* The recording fixture covers an initially distant hero, delayed capacity, mid-wave capacity limits, both marker outcomes, empty vectors, both creature strings, all fifteen reachable termination checks and the final removal flags.

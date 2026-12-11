# OakValeRevisited Main

The out-of-line original game and editor PDB procedures and both PUBLIC32 lists identify the public virtual Main of CCS_OakValeRevisitedScript. Its parent’s table is at 012F53C0, slot 2 at 012F53C8. The registered Main member pointer at 00EE8210 resolves through the matching slot-2 virtual-call thunk. The last RET is 00EE8384 followed by eleven INT3 bytes. OakVale starts at 00EE8390 and is the final callee. This object does not emit the owning vtable. There is no Ego_d record for the function.

FableWin records this and TRetVoid _Fail_Val. It proves both PostAddScriptedEntities calls, the OakBay query, inner and after-loop termination points, story entry 100 and the subsequent OakVale call. The original class base supplies the Game reference. The picked CCharString temporary at the IsRegionLoaded call is destroyed on both source paths.

* The plain version yields 172 of 181, losing the eight-byte zero initialization and one alignment NOP.
* Guarding the live IsRegionLoaded call with true short circuit, a false alternative, or true conditional gives 171 and eight relocations instead of eleven. These move or retain cleanup checks.
* Choosing between explicitly constructed CCharString arguments gives 194 and nine relocations.
* A separate folded expression involving the same query and string produces 181 with zero differing unmasked bytes and eleven checked relocations. Placing it after Game.PostAddScriptedEntities or after the logbook entry has identical output.
* No additional local is introduced. The conditional temporary’s flag shares the word VC7.1 subsequently uses for the actual OakBay CCharString, matching the selected frame.

The folded expression is marked Inferred under GOTCHAS line 230. The compiler experiments establish the mechanism, while the original unexecuted expression remains unknown. The literal agrees byte for byte including NUL. Neither the new leaf nor the literal has a registered self or relocation owner to rename. Existing PROVEN_LANDED_WRONG families are pre-existing and their canonical names are used. There are no mapped other weak functions or emitted vtables.

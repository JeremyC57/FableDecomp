# 00DAADD0 – CQ_NewOakValeIntroScript::Init

The selected primary now matches all 3,306 bytes and 212 bound operands in the factory and production RegisterScripts builds. The source, replay, provenance and current integration gates are in t1b/00daadd0/grouped/PROBES.md. The experiments below record earlier builds.

The source restores the original constant-false branch around the five-iteration deed loop. FableWin records int i and emits the branch at +0x176 before initializing the signed loop counter. Both original object records identify Init. The retail vtable 012D7A28 references it at slot 3. The last RET is 00DABAB9, followed by six INT3 bytes before Main at 00DABAC0. The leaf spans 3306 bytes.

The ordinary out-of-class source compiles to 3406 bytes under VC7.1 RTM /O2 /Oy /W3 /Gr. The initial 1879 bytes compare equal after masking object relocation operands. The actual change starts with the 23rd push_back, the female good-deed line ending in _30. The native code expands _Construct for the first 22 strings and calls 0044B110 for the last 20. The current object expands it at every site. All 42 native capacity-growth paths call 00433530. The leaf's six other mapped weak bodies match. The first build emitted a differing 280-byte _M_insert_overflow copy. The standalone leaf object defines no vtables.

A second source placed Init inside the actual class declaration and emitted the original constructor so the vtable took its address. This compiled to 1757 bytes with all push_back calls outlined. Forcing expansion of the original push_back wrapper gave 3406 bytes. Raising the optimizer budget selectively outlined _Construct but also changed overflow, timer, or placement-new expansion. Varying the definition order and lexical depth of _Construct/push_back did not reproduce the required split. These builds identify a compiler choice. Original object ordering remains undetermined.

The independently compiled fixture dirties the flags, counters, timer and deed array, preloads the vectors, and checks the restored values and exact 42-string append order. standalone-lld-run.log records PASS.

The retained object uses the upstream 00433530 owner’s uninitialized-copy expansion. The capacity-growth path matches all 316 bytes after independently resolving its seven operands, including four CCharString copy calls. GROWTH_OPERANDS.tsv records these fields. The packet checker passes all seven mapped selectable bodies. The primary still first differs at the 23rd append. No names changed.

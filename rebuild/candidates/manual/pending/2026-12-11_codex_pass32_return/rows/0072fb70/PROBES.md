# CTCDummyVillager::FrameUpdate

Retail 0072FB70 ends with RET at 0073006D. Two CC bytes precede the next function at 00730070. The VC7.1.3077 /O2 /Oy /W3 build matches all 1,278 bytes after resolving all 52 operands. The row emits no vtable. Slot 9 of the CTCDummyVillager table at 01266CDC points to the compiled method.

## Original control flow

Ego_r 00737FF0 and FableWin 0257A980 name the method in tc_dummy_villager.obj. Ego_d records the two CDefPointer locals, village_member, phero, shuffled_markers, signed def_index, two scoped ptc_village locals, facing_dir and the boolean test_line_of_sight. The first checks perform the smart-pointer dead test and the recreation permission check. The all-sentinel schedule uses the day counter and a frame delay for zero day limits, otherwise a day delay and the unscheduled frame sentinel. Both temporary definition references release at the end of this block.

FableWin +0614 initialises test_line_of_sight to false. Retail compares AL against 1 at 0072FDE0. The back edge stores true into AL and the saved flag, reaching that equality test on an unsuccessful scan. Consequently the routine performs one marker scan. The former two-pass draft incorrectly accepted a visible marker during a second scan. The native method retains both virtual call sites. Camera slot 3 tests the viewing frustum. Execution from the entry closes the loop before slot 6 can test line of sight. Among eligible hidden markers it keeps the one closest to the hero. If none qualifies, it asks for the village again, copies its parent position when available and rechecks the village before creation.

CreateVillager may leave the smart pointer null or dead. A living result normalises the direction from the creature to the hero and calls physics slot 32, ResetRHSet. FableWin's slot at +90h in its physics table resolves through thunk 01822DF5 to the decorated ResetRHSet method. Retail table 0125D2C4 slot 32 targets 006B1070. VTABLE.tsv verifies the self, both camera slots and the physics slot against the executable and packet table.

## Header and compiler evidence

FableWin TPI 2BA05 describes CThingFilter_IsNotBeingExclusivelyUsed with base record 260A9, std::unary_function<CThingObject,bool>, at offset zero. Restoring that base removes the extra empty-temporary write. The physical CRightHandedSet constructor remains visible and out of line at 00487050. Hiding its body changes scheduling at the call and general inlining removes the observed call. The shared ThingAlive.h declaration selects the out-of-line CIntelligentPointer<CThingAICreature> specialization at 004AB8F0. HEADER_PATCHES.json records these three opt-ins.

The existing scoped GetSubDef<CCreatureDef> size/frame-pointer body produces the physical 162-byte 00485815 copy and preserves the caller’s register allocation. Hiding the body produced a 1,316-byte caller. The nested smart dead check reproduces 007304C0. The squared-local GetMagnitude shape uses X*X+Y*Y+Z*Z, as in the FableWin debug computation. Both its inlined uses and the separate 33-byte 00C25970 body match. The alternate grouped Y/Z expression also matched the caller but changed six bytes in the standalone GetMagnitude owner.

## Physical selection and behavior

BINDINGS.tsv records all 52 direct operands. RESOLVED.tsv covers the matching sections and their operands across the caller and three physical companions, including the marker vector’s 216-byte overflow owner at 0062E190. COMDATS.tsv inventories every exported function section and reports all 20 mapped copies. The marker and CCreatureDef names are checked as NUL-terminated bytes in the retail image and candidate’s static data. NAME_PROPOSALS.tsv records the old and canonical entry names and their original PDB evidence.

The standalone fixture and selected 0072FB70 object each pass 8,192 scenarios. The fixtures cover the alive and permission exits, absent creature subdefinitions, day and frame scheduling and release counts, unavailable village lookups, empty and nonempty marker lists, null/dead/wrong-definition/exclusively used/visible markers, closest eligible marker, village fallback, creation failure, dead spawn and live-spawn orientation. All scenarios check a zero line-of-sight call count. Virtual stubs count dispatches at the real slots. The base definition is present when GetSubDef is called, as required by the original caller.

verify.py also executes all cases with the four production objects in both orders. SELECTED.tsv records the selected physical code for each order. With the subject first its byte-identical marker push_back copy wins. With the companion first the dedicated 0062E7E0 copy wins. The liveness and shuffle calls select 004AB8F0 and 007304F0 in both orders. Each owner also has an independently selected 4,096-case standalone and linked fixture.

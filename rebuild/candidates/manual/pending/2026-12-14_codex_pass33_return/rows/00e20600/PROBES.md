## Pass 33 selection

The packaged pair is selected from `owner-checks/escort-nav63/work/standard/00e20600.cpp` and `owner-checks/escort-nav63/work/standard/00e20600_test.cpp`. See SELECTION.tsv and the supporting records in that source directory. The earlier copies that changed are preserved in prior/00e20600/. Earlier probes below describe the original controls.

# Escort trader and cutscene ownership

The original SRC_FAIL came from the strict shared header build. The inherited in-class Main, constructor, getter and factory route addressed it. The new build retains all 14,510 bytes and 663 fields, including the 14 calls to the seven corrected escort methods. The old 14 unequal copies fall to two, 006e7b80 and 006e7bd0. Current stock copy counts are 24 EQ, 18 NOADDR and two NEQ.

## Controls and names

ESCORT_CONTROLS.tsv compares 35 builds. Mask bits 1 and 2 select declarations for map index and clear, 4 forces handle assignment, 8 uses the ordinary shared counted pointer model, 16 expands the resource base, 32 selects the scripted handle release around CCountedPointer.h, 64 drops the movie counted destructor declaration and 128 selects ReleaseData. The selected mask 43 retains the actual assignment, factory and cutscene bodies. Without the scoped release, mask 11 adds a bad 007e70e0. The complete-member model had only declarations for sharing and construction. Restoring the bodies recovers 80 and 72 bytes for the assignments, 145 for the factory and 499 for Scythe. The argument and cast clears both call their map owners. Tree-only controls introduce 5-byte wrapper copies. Retail at 01255174 reads HERO. This supersedes the placeholder note on the old global Scythe source.

The two map owners replace unrelated OnKill names. The fishing organiser and macro runner use these same bindings. The prior global CQS_ScytheInfoScript omitted NScript. Both PDBs and the registered caller at 00e2a320 confirm the correction. GROUP_FIELDS.tsv covers its 24 fields including six changed names and the factory's six unchanged fields. CUTSCENE_BINDINGS.tsv, CUTSCENE_PUBLICS.tsv and the five nested proposals record each naming and selection change. The old 00e2a900 must not be linked as another copy. The only proposed definition is in this held group. The new factory refers to the same opt-in in the parent header. Add the fishing PATCHES.json as well. Dry application alongside the other header deltas found each anchor once.

## Executables

SELECTIONS.tsv and LINK_FIELDS.tsv cover 25 selected functions and 7,409 actual linker targets in eleven links. The primary has 136 physical table entries in every image. The fixture, both script orders, both scene orders and both factory orders each passed 14,559 cases. Both thread and both parent orders each passed 612. The parent images really select all seven escort siblings, covering 14 direct calls. In parent0 196 fields resolve in the main object and 450 at boundaries. In parent1 those counts are 96 and 550. Both have three CRT entries. See compatibility/escort for the independent seven-method checks and the cancellation-only scope of the two full parent runs.

Each scene and factory link additionally executes 64 Scythe combinations using both map owners. Both movie branches, the HERO lookup, counted handle assignment path, camera changes, pause balance, runner arguments and two clears are tested. The macro runner is a fixture boundary. The two factory links explicitly allocate traders with and without master data. factory0 selects 00e1e7a0.obj, factory1 selects 00e20600.obj. Both have six correct physical operands. The linker reports LNK4078 for mixed .rdata attributes. Fixture bindings matching known owners are all selectable.

## Remaining holds

The one counted movie release at +2ab2 still needs 006e7ab0. Removing its declaration gives correct 66/87 movie copies but a 14,478-byte primary and 537-byte Scythe. The present 25/46 movie bodies are unequal, including the reachable complete instance. Four additional external strong definitions remain for TRetVoid::Return, the timer constructor and destructor and the default CScriptThing constructor. PlayCutscene is a fifth external strong member relative to Main. The OnPredicateFail slot has the prior Hook@T conflict. The historical RunCutsceneMacro model and its pre-existing copy and binding failures remain separate. No landing, exemption or tracker change is asserted. The original build and its logs are preserved in navagent33/escort/prior.

## Earlier controls before this revision

### Escort trader

The original strict-header failure is corrected. FableWin register_scripts.obj module 23 explicitly marks CTraderToEscort::Alloc (0002:021775f0), its constructor (021776b0), GetParentScript (02177700) and Main (021789c0) inline. The four definitions now live together under the add-only class opt-in. An anonymous factory address reference retains the factory. This removes three of the eight external strong siblings. The 3077 primary matches across 14,510 bytes and 663 fields.

The test links the production object with shared declarations. It runs 14,559 scenarios including cancellation in the standalone and both script orders. The two real thread orders use 00F35B30 and 00CB7940 for 612 scenarios each. They cover the reward pool, greeting and quest offer, delays and refusals, follower changes, hit and proximity dialogue, getting lost, front and rear entrances, the closed gate, payment levels, departure, door and exit checks. SELECTIONS.tsv checks the actual method and 136 selected slots in all five builds. The unbound private OnPredicateFail in slot 5 maps to 00E1E850 (retail factory 00E1E7A0 stores table 012E151C), conflicting with the old Hook@T label.

Keep held. FIELD_PROOF.tsv records the existing timer respell and six owner conflicts that need the NScript class names, plus 00E24090 ForceDisableFollow with no registered target. These are proposals only. No global renames. Removing PlayCutscene gives 14,919/715. Removing just TRetVoid::Return gives 14,734/688 and making it inline gives 14,527/664. Removing the timer constructor, timer destructor or empty script-thing constructor separately yields 14,430, 14,382 or 14,494 bytes. The grouped candidate still has those five external strong definitions and 14 unequal copies including the reachable movie destructor. See checks/00e20600/copies.tsv. No linker suppression or check exemptions.

### Pass 33 escort caller update

The six namespace splits and the unregistered 00e24090 in the original FIELD_PROOF.tsv now have exact proposals. Apply the seven BINDINGS.tsv records and the comparison correction together. ESCORT_NAMES.tsv and compatibility/escort/README.md document the PDB signatures, why they changed, the 14 physical calls and joint controls. The remaining strong-definition and unequal-copy holds above still apply.

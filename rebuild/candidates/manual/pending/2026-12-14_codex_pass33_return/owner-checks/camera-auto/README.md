# CGameCameraManager::SetAutomaticCameraControl

This is a grouped proposal for review. The sound helper has internal linkage, so adding its caller as an isolated object would leave an anonymous symbol unresolved. Use combined.cpp once instead of compiling the three old sources at 00699090, 00698a30 and 0065f604 alongside it. The shared vector-map lookup is selectable. This folder's PATCHES.json adds only the camera method declaration under FABLE_RETAIL_AUTO_CAMERA_CONTROL_PASS33. It remains separate from the central patch until integration.

## Why the names change

FableWin S_PUB32 supplies the exact names in NAMES.tsv. The two literal addresses, argument order and all nine call destinations agree between the previous and current caller. JOINT_NAMES.tsv compares all 24 fields of the three replacement bodies. Eight caller fields change spelling, with no changed destinations. No new public name is needed.

* The former ScopedGuard is a CCharString at 0099ebf0, with length -1 typed as long. The calls at +4a and +80 use its destructor at 0099eae0. Both literals name camera sounds. The production string code and lifetime checks validate both uses.
* The former Sub100::get receives the address of PObservedThing at +100. It is CBaseIntelligentPointer::GetPItem. The temporary string reference is the stack argument for the following sound playback call.
* Inner_call_edx was a placeholder. The actual helper takes a const CThing pointer, the camera definition by const reference and the sound name by const reference. The anonymous namespace token changes with the source path. Only that compiler-generated token differs between its PDB, separate caller and combined build. The caller and helper resolve to one identical decoration inside the combined object.
* PushCurrentManualMode retains its public name. The two flags are the existing UsingCameraManually and BlockModeChange members. The failed automatic switch leaves BlockModeChange unchanged.

## Recheck with 3077

Use /D_USE_ANSI_CPP /W3 and the patched include tree. The default optimization for production and the exercise driver is /O2 /Oy. The existing GetSubDef owner uses size optimization and a frame pointer. The combined source limits those options to that specialization and restores defaults. The three subjects are exact at 157/11, 230/9 and 162/4 bytes/fields and the lookup is exact at 60/0. JOINT_COPIES.tsv has five equal copies and 28 unreachable sections without addresses.

The isolated /Od test includes the source once. The two exercise links use the same caller with real strings and intelligent pointers, with sound and stack operations at the fixture boundary. Define FABLE_TEST_REAL_CAMERA_STRINGS and FABLE_TEST_REAL_CAMERA_POINTER for exercise.cpp. PHYSICAL.tsv and FIELDS.tsv cover those two builds.

The final two links use the objects from INPUTS.tsv in forward and reverse order with /opt:ref /opt:noicf /incremental:no and bufferoverflowu.lib. Compile sound.cpp separately at /Od. The definition lookup, map search and sound decision now run through production bodies. The fixture supplies the manager, observed actor, camera stack, component services and sound playback. It checks no actor, no subdefinition, missing component, empty map, criteria, direct sample, unchanged references and both control states. Each of the five images passed 8,192 cases. No live audio device was exercised. LINK reported LNK4078 on .rdata.

JOINT_BODIES.tsv and JOINT_FIELDS.tsv cover seven live functions and 30 fields per order. MERGED.tsv compares emitted sections and normalized relocations from the four units against the merged candidate headers with this declaration added. The other camera callers at 00698b20, 00698c30 and 00698e40 still need review for shared anonymous ownership.

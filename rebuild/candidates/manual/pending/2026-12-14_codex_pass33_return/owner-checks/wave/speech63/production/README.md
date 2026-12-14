# 00ee91e0 grouped evidence and proposed cleanup owners

**Disposition.** Keep the individual script row on hold. The grouped build matches the call sites and the two original functions. The isolated script still differs when compiled with just its factory. This directory is an isolated proposal. It makes no changes to the primary, headers, or either frozen registry.

## Original problem and two names

The first hold was RELOC_IDENTITY. The prior 613-byte Main matched after masking 28 relocation fields. Its +0x9a and +0x1f3 calls shared one set destructor name even though the instructions lead to 004d0740 and 004d0e20. Those addresses also had one shared synthetic CRetailTree_erase004cf810 destructor name. Neither entry has a frozen incoming tracker operand. The retail direct calls are in rows/00ee91e0/SPEECH_SITES.tsv.

The evidence supports the following assignments as linked proposals. The equivalent 66-byte bodies alone cannot choose the order.

| Main field | Native entry | C++ member | Evidence |
| --- | --- | --- | --- |
| +0x6c | 00a394d0 | constructor of the unsigned-long tree | Prior respell and the game's slot 596 parameter |
| +0x9a | 004d0740 | destructor of the tree | First cancellation expands the set wrapper, leaving the member destructor |
| +0x1bb | 004cff70 | clear on the same tree | The cancellation within playback expands both wrappers |
| +0x1c4 | 004cffb0 | destructor of the tree base | Releases the sentinel immediately after clear |
| +0x1f3 | 004d0e20 | destructor of the set | Ordinary lifetime exit calls the outer container destructor |

FableWin procedure 4465296 gives the entries type at TPI 0x8f3e and the six set cleanup sites in rows/00ee91e0/DONOR_SET.tsv. FableWin used another STL implementation. The physical game interface at owner-checks/wave/dialogue63/SLOTS.tsv takes std::set<unsigned long>& at slot 596, and the corresponding 008a0cb0 and 009c8990 objects both supply the 51-byte erase at 004cf810. The STLport 4.6.2 tree type follows from that set's key, identity, comparator and allocator. The independent 004d1d50 object places its tree destructor before the set destructor in COFF order, just as this script does. See rows/00ee91e0/DESTRUCTOR_CROSSCHECK.tsv. The first cancellation and final scope depth are reconstruction choices. They are not PDB statements about which of the two 66-byte copies the compiler inlined.

BEFORE_AFTER.tsv compares all 54 operands across Main, HilightGuildTeleporter and Alloc. Only the +0x9a symbol in Main changes from the prior comparison. The standalone proposed destructor owners each correct their own name and the old Erase stand-in at +0x13 to the original _M_erase at 004cf810. The second field stays free. See both BINDINGS.tsv files for exact spellings. The new and old objects share both field offsets and all bytes. Each new subject is a template instantiation with a declaration-only driver. Both link permutations separately execute 8,192 empty, left and right tree cases for each destructor, including sentinel allocation and storage guards. Both subjects and both recursive erase copies match in the linked images. The proposals require the earlier three tree ports together, including retirement of the stale 004cff70 OnKill label.

## Source and controls

The pair uses the guarded Main declaration in engine/CGlobal_DebugCycleThroughSpeechScript.h and the existing constructor opt-in. The FableWin module 23 inlining flag motivates defining Main in the class. The R2 address helper references only Alloc. It emits the 46-byte original factory and the 27-byte constructor plus the script table. The reference variant of CLevelScriptNoMasterBase now initializes Game as a reference when that declaration is active. CCountedPointer's existing copy has a guarded inline request for the actor handle. CV_TrophyDealerScript.h adds the real HilightGuildTeleporter declaration. Nothing changes when the opt-ins are absent. The production comparison includes the real marker procedure in the same source. It calls the 66-byte actor destructor at +0x18b and independently matches the entire prior 405 bytes and 23 fields. It must never be linked together with the old standalone 00ee71a0. The Alloc definition likewise needs an R2 co-selection before use in any project-wide build.

CONTROLS.tsv records stock compiler controls for the pair and both individual procedures, including the declaration-only actor and factory cases.

* Both marker and script configurations reproduce Main at 613/28, the marker at 405/23 and Alloc at 46/3. Exchanging the placement of the marker and the factory address reference preserves these results. This is a small grouped comparison and is insufficient to authorize the project-wide object mode in packet/docs/EXTRA_RULES.md.
* The isolated R2 factory is 46/3. The script and factory without the marker give 590/31. A qualified actor destructor helper alone can make Main exact but exists only to affect compilation. The December 8 compile-order ruling excludes that helper. It appears only in controls. Neither final grouped source calls it.
* Explicitly instantiating the real tree clear controls its availability to both complete destructors. Removing it leaves Main exact, but both emitted destructor bodies shrink to 25 bytes. Omitting the copy opt-in moves Main to 599 bytes. A wrong camera mode produces 605 bytes and fails the comparison.

## Physical coverage

Use safe-thread/ and safe-speech/ for the grouped physical evidence. The subject is identical to thread/ and speech/ respectively. The revised /Od fixture derives the actor and handle doubles from the real classes. It calls the production copy constructor at 004abe90 and the original handle constructor at 007e72a0. The two CBaseClass methods at 0099a2d0 and 0099a2e0 come from the verified cache compiles. In each directory INPUTS.tsv pins the linked inputs. group0 uses that order. group1 reverses every object including the driver. SHARED.tsv is empty, confirmed independently by intersecting the driver's defined functions with every other input's defined functions.

Both complete orders run 4,096 marker lifetimes and 688 or 816 speech and cancellation cases per executable. Each verifies 92 fields, 122 table cells and respectively 39 or 38 matched bodies with no unresolved production targets. KEYS.tsv records the selected copies for the primary, its real sibling, both kinds of cleanup, Alloc and the actor/handle entries. Of the 122 slots, 99 use test services for unrelated operations or lifecycle hooks. ALIAS.tsv checks the identical physical addresses for the compiler's scalar and vector deleting spellings on the two script tables. REVIEW.tsv is empty in all these groups. The stock linker reports LNK4078 on the runtime's .rdata attributes.

### Prior controls

The original thread/ and speech/ inputs used owner permutations with the driver last. The stock checker reports 18 EQ and six NOADDR on each grouped object. There are no unequal or reached unbound copies. The three RELOC_NAME warnings are the stale names of the two complete destructors and the tree base. The known strong marker body belongs exclusively to this grouped comparison. These are not standalone production results.

In the two group links the optimized objects trade places and the unoptimized test provider is last. Each link executes 4,096 marker lifetimes, then 816 speech cases in speech/ or 688 with the native active-thread method in thread/. Each checks 121 table cells in five production tables, including the script and its base. The script and marker use 35 matched methods in speech/ and 36 in thread/, with 88 fields in each. Both maps point the vector and scalar deleting spellings to the same physical bytes at the two script tables, checked by ALIAS.tsv. The grouped REVIEW.tsv files are empty. A slot supplied by the driver is an ABI and pointer check only. The remaining script host, UI, strings and unrelated virtual methods are fixtures. The tests do not run a full game.

All links used /OPT:REF /OPT:NOICF. The stock runtime reports LNK4078 for sections with different .rdata attributes. The CONTROL files retain a complete reversal including the test provider. It runs successfully but selects seven shorter or different /Od actor and resource copies. FIXTURE_COLLISIONS.tsv shows the sizes. The proposed set and tree entries themselves remain exact even in that reversal. The safe-thread/ and safe-speech/ comparison above supersedes this driver and removes those overlapping definitions in both orders.

## Replay from pass33

Run the following scripts with ../venv/bin/python under agent33 in this order. The tests use /Od /W3 and the subjects use VC 13.10.3077 /O2 /Oy /W3. Do not install the controls as source.

1. wave_speech_dtors63.py
2. wave_speech_physical63.py
3. wave_speech_orderproof63.py
4. wave_speech_grade63.py
5. wave_speech_controls63.py
6. wave_speech_driver63.py
7. wave_speech_final63.py

## Additional controls after the grouped comparison

The fixed ascending register_scripts probe, its three required Haunted House calls and the failing negative order gate are in ../haunt63/README.md. These results supersede the earlier ghost order trials. They are separate from both working marker links.

The following tables live in the parent speech63 directory. The control with just an anonymous call to Main emits the correct actor methods and combines the two early cancellation paths, producing 584/26 with clear, base and set cleanup. It omits the separate tree call and one actor call. The R2 factory-only control instead produces 590/31 and a 46-byte scalar deleting actor in place of the required 87-byte body. Its complete actor destructor is absent. Changing only that actor destructor to a strong body makes both the 613-byte Main and the 87-byte deleting destructor exact. The complete destructor at 004aa840 is owned separately, so R3 excludes this variant.

| Trial table | Script under agent33 | Scope |
| --- | --- | --- |
| ACTUAL | wave_speech_actual63.py | Actor declaration only, ordinary and forced query, implicit, in-class, externally defined, depth and strong actor controls |
| ACTOR_REAL | wave_speech_local63.py | Separate ctor, destructor and query decisions. The earlier ACTOR_STRONG batch used a qualified call for PImp and is superseded |
| RELEASE_ACTUAL | wave_speech_release63.py | Actual actor counted-pointer cleanup, conditional decrement and nested checks |
| TERMINAL | wave_speech_terminal63.py | Inline depth at cancellation and normal exit. VC7.1 rejects auto_inline inside a method with C2156. TERMINAL_RECHECK reruns 0playback1 after an interrupted header read |
| LIFE_SCOPE | wave_speech_lifetime63.py | Normal and interrupted lifetimes with common cancellation exits |
| SELF_MAIN, SELF_SET | wave_speech_self63.py, wave_speech_realset63.py | Qualified self invocation, set and tree destructor depths, forced and default wrappers |
| VIRTUAL | wave_speech_virtual63.py | Depth at the actor, factory, counted pointer, class definition, constructor and body |

No isolated form passed all required fields, selectable bodies and source ownership. The R2 reference to the real factory is its only emission support. The explicit tree clear instantiation has a real site and is required for both emitted 66-byte bodies. The actor-only emission helper and the duplicate strong destructor are diagnostic controls only.

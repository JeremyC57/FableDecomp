# Bandit mission registration and movie ownership

Keep the original candidate and fixture under ../bandit-movie/mission/selected. These isolated VC 13.10.3077 probes do not replace the candidate or authorize a grouped build. The Pass 32 scope question is addressed separately in ../bandit-movie/mission/README.md, SCOPES.tsv and the editor call comparison there. The remaining release failure is selection of the two short movie bodies. In the earlier live subject-first image, 006e7b80 and 006e7bd0 select 25 and 46 bytes instead of 66 and 87. The earlier owner-first image selects the longer bodies. No new fixture or linked image is claimed for the rejected objects below.

## Real registration

The landed quest Main at 00d038e0 creates a CSpawnedFunc for BanditKingMissionProcess. This experiment uses the original Main body with Game as a reference in the shared script model. The lexical mission name, thread string and all target names stay unchanged. RegisterMain at 00d03820 adds the Main virtual method through its thunk. The quest Alloc at 00d12920 takes the actual script data and game arguments and constructs the quest. Its address is retained through the existing registration reference. No unrelated script or order helper is needed.

In rcold3 the factory stores 012c88e0 at +27. SLOTS.tsv records the five entries, including Main at slot 2. The first is the compiler's E reference and the corresponding G body is 30 bytes at 00d12960 with CScriptBase cleanup at 00cbd510. This is object evidence only. Main has 2,419 bytes and 190 fields, including the thread name at +5dd and a DIR32 member address at +607, addend zero, targeting 00d109f0. The 162 nonliteral references agree with frozen relocation or self names. The remaining 28 literal references match the data in the executable. The 139-byte RegisterMain, 34-byte quest constructor and 54-byte factory also match with retail fields restored. Main is strong in this probe. It cannot be added alongside the frozen Main. Registration experiments with extra strong methods are diagnostic only.

## Negative controls

SCREEN.tsv covers 179 compiles. The masked column compares code against the previously matched mission. ordered_fields compares the entire offset-to-symbol, type and addend map. ordered_destinations compares only the sequence of operand tuples. An equals mark beside a helper size means its body matched the retail extent with fields restored. Each trial uses /O2 /Oy /W3 with /d2inlS15 unless the script selects /Og- /d2vol9 or combines /Og- and /d2inlS15 in placed.py. Flags embedded in inherited comments may describe the original source.

| Trial | Mission bytes and fields | Counted, complete, deleting movie | Failure |
| --- | --- | --- | --- |
| rcold3 | 3890 / 216 | external, 25, 46 | P calls correct at +44c and +d4b. Both selectable shorter copies survive. |
| rordinary3 | 3848 / 212 | 53, 66, 87 | Both sites call the complete movie destructor. |
| dlate03 | 3890 / 216 | 53, 66, 87 | Correct masked code, wrong symbols at +44c and +d4b. |
| mix3_7 | 3874 / 214 | 53, 66, 87 | Counted calls at +44c and +d48. The two base teardowns at +455 and +d51 call the resource base destructor directly. |
| rhot3 | 3912 / 218 | 53, absent, 87 | Two temporary CScriptThing cleanups expand into counted and base calls, as in crown-raw. |

All eight trials matching both the mission bytes and fields have the two short movie definitions. Six trials match the masked code and all three movie body sizes but call ReleaseData. COUNTED.tsv restores the two distinct bodies for dlate03. Both have 53 bytes and one delete field. The destructor is 006e7ab0 and ReleaseData is 006e7af0. The two requested calls target 006e7ab0. No renaming or alias is justified. FIELDS.tsv exposes the two discrepancies between the restored targets and frozen symbols.

mix3_7 combines the ctor-local depth from ../king-author63/ctor/sig0_5 and one-member scope with the registered factory, RegisterMain and ordinary Main. The combined paused-movie variants in pause.py and combine.py model the repeated StartMovieSequence and PauseAllNonScriptedEntities lifetimes with inferred C++ owners. Neither the new type names nor their nesting are sourced from debug records. The extra scope can change the stack and offsets, yet the same resource-base calls survive. All thirteen joint.py registration layouts using the crown-raw scoped movie and /Og- /d2vol9 retain the same 3912 / 218 result.

childmix31_3 and childhot31_3 include the real CCampHostage, CBanditForger and CCampHostageGuard bindings and the quest Init and WatchForTermination. Each child allocation matches its own 145 bytes. The three child Main bodies differ from retail. WatchForTermination differs despite a 305-byte extent. Init matches all 514 bytes with fields restored. Neither extended registration changes its mission's masked hash. No replacement of a child or its owner is proposed.

## Reproduction and limits

From the pass33 directory set d=owner-checks/bandit-nav63 and use PYTHONPATH=.:$d ../venv/bin/python -u $d/report.py to recheck the seven retained object witnesses and regenerate the tables. SUBJECTS.tsv gives section selection, masked hashes and body results. OBJECTS.tsv gives the complete file hashes. LITERALS.tsv includes the 37 string references and float at +48e of the two masked mission matches in the seven. SITES.tsv gives the constructed cleanup sites. The prior candidate supplies the independent 216-field mission reference. The scripts base.py, joint.py, late.py, pause.py, combine.py, family.py (arguments 7 24 1 2 4 31) and placed.py generated the correspondingly named logs. Variants outside the seven retained object witnesses can be regenerated by those scripts. Header overlays are confined to this directory. No global manifest, source, object or ledger changes are required by this comparison.

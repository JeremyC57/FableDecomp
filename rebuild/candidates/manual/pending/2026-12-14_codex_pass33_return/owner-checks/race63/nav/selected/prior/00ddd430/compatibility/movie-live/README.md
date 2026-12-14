# Counted movie lifetime, 00ddd430

This supplemental test links the unchanged subject. The ordinary fixture checks empty movie handles. Here each StartMovieSequence installs a live payload, with one owner or with a second owner constructed by copying its counted pointer. The unpause callback checks both reference counts before cleanup. The shared case requires one surviving reference at the next movie or when the script returns. The final callback deletes a movie through its virtual base. Its own nonempty PImp must release a second payload exactly once. The immediate count measures callbacks for the outer payload, including final releases delayed by the second owner.

The script can cancel before the first cutscene while the player and guard are both scripted.

Both link orders gave these totals per executable.

```text
movie starts 39744 single 19872 shared 19872 immediate 39744 nested 39744 normal 37440 interrupted 2304
00ddd430_TEST PASS 44352 race, timer and movement cases
```

## Build and link

Use stock VC7.1 RTM 13.10.3077. Compile live.cpp separately with /Od /W3 /D_USE_ANSI_CPP and the shared packet headers. Omit /EHsc. Compile each frozen landed source ending _006e7ab0.cpp, _006e7b80.cpp or _006e7bd0.cpp separately with /O2 /Oy /W3 /D_USE_ANSI_CPP. INPUTS.tsv identifies these inputs. Use /incremental:no and /map for each link.

* Owner-first uses 006e7ab0.obj, 006e7b80.obj, 006e7bd0.obj, 00ddd430.obj, live.obj, bufferoverflowu.lib.
* Subject-first uses 00ddd430.obj, 006e7ab0.obj, 006e7b80.obj, 006e7bd0.obj, live.obj, bufferoverflowu.lib.

SELECTIONS.tsv lists the objects selected by each map. Each linked body agreed with its object including all resolved operand values. The movie vtable selected the listed deleting destructor and CBaseObject::Validate in both links. Each EQ owner has the expected length and agrees with retail at all non-relocation bytes. Its relocation targets also agree with the recorded bindings. Both links reported LNK4078 for mixed .rdata attributes.

The subject-first link selects the 25- and 46-byte copies. Owner-first selects the 66- and 87-byte copies. This verifies behavior in both orders for these cases. The pick-any hold remains.

PRIMARY.tsv records the original subject body in the supplemental links. Each call or data operand was checked against its linked symbol or exact literal before rebinding it to the retail target in FIELD_PROOF.tsv. The resulting primary matched the full retail extent. The two call columns list operand offsets in the primary. Each emitted script table slot was checked against its selected symbol. The supplemental fixture defines no counted movie pointer destructor.

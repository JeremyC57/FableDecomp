# CTCPhysicsStandard::SetRHSetAsFlushOnNormal

The production source now matches all 310 retail bytes with seven verified relocation operands. The two trig helpers return the grouped result of a double-precision CRT call. The existing GFSqr implementation returns the ungrouped product, and Normalise passes the left-associative sum of the three squares to GFFastOneOverSqrt. VC7.1 RTM emits both original virtual calls and the exact Newton and vector store ordering. The final return ends the native body at offset 310. [Compiler grade](CODE_CHECK.txt) · [Retail extent](NATIVE_EXTENT.tsv) · [Add-only header changes](PATCHES.json)

The production object and its independent test ran in both orders. Each link selected the subject’s body and passed 10,288 direction and aliasing cases. The linked bytes and all seven physical operand destinations were inspected in each PE. The original table symbol and all six literal pool operands resolve correctly. The 11 unmapped copies in the stock checker are unreached. [Both link maps and runs](compatibility/verified-links/NATIVE_WINNERS.tsv) · [Decoded PE operands](compatibility/verified-links/PHYSICAL_OPERANDS.tsv) · [Eight-gate review](LANDING_REVIEW.md)

## Earlier compiler trials

VC7.1 RTM emits the full 310 bytes. Fifteen nonrelocation bytes differ between offsets +0x19 and +0x2f. Retail loads the normal pointer immediately after the second virtual call, then subtracts the quarter turn. The object loads the pointer after loading zero pitch. Retail loads the reciprocal-root exponent before fcos. The object loads it immediately afterward.

Pass 33 compiled 160 initializer and reciprocal-root variants, 192 cross-product expression variants, and 120 combinations of normal argument ownership, initialization and forward-vector construction. The retained source uses the named debug locals and the original virtual calls. The independent object test passes 10,288 direction and aliasing cases, including 2,048 reproducible triples tried against each storage location.

ALIGNED_NATIVE_OPERANDS.tsv validates all seven fields at their native instruction positions. The compile results are in ../../agent33/ANGLE_00723e50.tsv, ../../agent33/CROSS_TERMS_00723e50.tsv and ../../agent33/VARIANTS_00723e50.tsv.

An additional 180 exponent, table-index and mantissa constructions and 168 normal reference, component and cross-product constructions were compiled. None matched the two instruction orderings. See ../../agent33/SEED_FIELDS_00723e50.tsv and ../../agent33/NORMAL_COMPONENTS_00723e50.tsv.

A further 162 float and double trigonometric signatures and helper expressions retained the same closest score of 295 of 310 bytes. The results are in ../../agent33/TRIG_FORMALS_00723e50.tsv.

Pass 33 also tried 81 forms of the two orientation setters. Sixty-four compiled against the existing vector API and none changed both scheduling decisions. See ../../agent33/SETTERS_00723e50.tsv.

An additional 45 processor, instruction-set and floating-point options were tested under RTM. None matched the native extent and instruction bytes. The complete compiler grid is in ../../agent33/PROCESSOR_00723e50.tsv.

A further 61 aliasing, inlining, instruction-selection and per-method optimization trials are recorded in ../../agent33/SCHEDULING_FLAGS_00723e50.tsv. None produced the complete native match.

FableWin debug instructions load `xy` as a float and subtract a double-precision quarter turn. Both donor symbol streams identify the named vector and angle locals. The retail subtraction at +0x1d uses a four-byte constant. With the release compiler, 108 literal, type and placement variants and 108 inline-vector construction and argument-order variants left differences in the scheduled instructions. See [module local records](../../agent33/DONOR_PRIMARY_LOCALS.tsv), [FableWin instructions](../../agent33/FABLEWIN_00723e50.tsv), [double-constant grades](../../agent33/DONOR_DOUBLE_ANGLE_00723e50.tsv) and [inline-order grades](../../agent33/VECTOR_INLINE_ORDER_00723e50.tsv).

Compiler identification in the FableWin and Ego_r CodeView S_COMPILE3 records gives frontend and backend 16.0.40219.1 for both corresponding donor modules. See [donor compiler versions](../../agent33/DONOR_COMPILER.tsv). The 216 inline angle-expression cast and parenthesization trials reached 295/310 bytes. The release compiler /Zi build emits the same 310 bytes and fifteen scheduling differences as the default compiler run.

The RTM inline-budget grid also retained the native discrepancy, across the release /d2inlT settings in [compiler grades](../../agent33/INLINE_BUDGET_00723e50.tsv).

Latest RTM experiments cover 48 compilations in [ORIENTATION_LOCALS_00723E50](../../agent33/ORIENTATION_LOCALS_00723E50.tsv), best aligned score 104.

The 56 additional release-compiler trials in [PHYSICS_INLINE_BOUNDARIES_00723E50.tsv](../../agent33/PHYSICS_INLINE_BOUNDARIES_00723E50.tsv) test the boundaries of vector argument, return construction and normalization, with a best aligned score of 290/310.

The release and debug S_FRAMEPROC records both report that SetRHSetAsFlushOnNormal had no explicit inline specification. An additional 128 original reciprocal-root Newton expression and temporary variants achieved at most 295 of 310 bytes. See ../../agent33/OWNER_FRAMEPROC.tsv and ../../agent33/NEWTON_SCHEDULE_00723e50.tsv.

A further 72 exponent and mantissa scheduling forms in the active reciprocal-root helper tested signed and unsigned initialization, bias decomposition, and table-before-exponent evaluation. The best remained 295/310 aligned bytes with the first change at +0x19. See ../../agent33/EXPONENT_NATIVE_SCHEDULING_00723e50.tsv.

Seventy-two additional ordinary C++ forms bound orientation and frame references or varied when the two vectors and their receiving object were evaluated. The best matched 295 of 310 bytes. Results are in ../../agent33/PHYSICS_ORIENTATION_REFERENCES_00723e50.tsv.

The 512 cross-product and trigonometric expression combinations preserved the seven input operands. The closest result still matched 295 of 310 aligned bytes. See [the RTM grades](../../agent33/PHYSICS_TRIG_CROSS_GROUPING_00723e50.tsv).

A separate ABI layout trial combined package alignment, virtual-base displacement and for-loop scoping settings. Of 45 requested combinations, 27 compiled with the required shared layout assertions. The closest of those matched 295 aligned bytes. See [release layout grades](../../agent33/NATIVE_LAYOUT_FLAGS_00723e50.tsv).

The shared one-byte-aligned vector option has donor evidence from embedded C3DVector members. Across 32 successful combinations of this option, reciprocal-root forms, constructor forms and cross-product forms, the best score was 295/310. See [per-vector layout grades](../../agent33/PHYSICS_DONOR_VECTOR_ALIGNMENT_00723e50.tsv).

The 512 quarter-turn, trigonometric and reciprocal-root expression combinations preserved the same closest result of 295/310 aligned bytes. See [per-combination grades](../../agent33/PHYSICS_TRIG_SEED_DEPENDENCIES_00723e50.tsv).

I followed the FableWin calls from the primary through angle construction, the three-component vector constructor, both trig wrappers, the three GFSqr calls and the reciprocal-root helper. The editor helper loads both Newton coefficients as doubles. The editor normalizer rounds the sum of squares only when passing it to that helper. Across 96 builds varying the two coefficient precisions, quarter-turn and rounding at those two float argument boundaries, VC7.1 emitted 310 bytes and seven operands each time. The best result retained the two scheduling differences. [Donor call targets](../../agent33/FABLEWIN_PHYSICS_HELPERS.tsv) · [96 compiler grades](../../agent33/PHYSICS_DONOR_FLOAT_CONSTANTS_00723e50.tsv)

Forty RTM builds restored the two genuine virtual overrides from tc_physics_standard.obj. They varied whether the original GetFacingAngleXY and UpdateOldRHSet implementations were visible before or after this caller. All retained the same 310-byte extent, seven operands and the same closest result of 295 aligned bytes. [Per-build grades](../../agent33/PHYSICS_NATIVE_VIRTUAL_CALLEES_00723e50.tsv)

The adjacent CTCPhysicsStandard methods SetRHSetAsFlushOnGround, SetRHSet, ResetRHSet, ResetInterpolation and UpdateInterpolation were compiled before and after this method in 48 combinations against the same class. All 48 produced the same 310-byte body and seven operands, with 295 matching nonrelocation-aligned bytes. [48 RTM grades](../../agent33/PHYSICS_ADJACENT_ORIENTATION_CALLERS_00723e50.tsv)

The original donors call double-returning GFSin and GFCos from the angle initializer. I compiled 64 VC7.1 variants that selected the CRT overload directly, with global qualification, or through the double function pointer or reference type, and varied the grouping of the magnitude, pitch and radian scale. Thirty-six builds retained the 310-byte extent and seven operands. The closest still matched 295 aligned bytes. [RTM overload grades](../../agent33/PHYSICS_CRT_DOUBLE_OVERLOADS_00723e50.tsv)

Seventy-two builds tested folded local or namespace constants at four original sites, including the quarter turn, two-pi scale, Newton coefficients and integer exponent bias. Forty-eight additional builds exercised base and derived virtual receivers for UpdateOldRHSet and GetFacingAngleXY. Thirty-two compiled with the shared declarations. Another 288 builds varied the component constructor, angle initializer and original three-argument cross-product construction. All 288 retained seven relocations. The best in each group remained at 295 aligned bytes. [Folded constants](../../agent33/PHYSICS_FOLDED_CONSTANTS_00723e50.tsv) · [Virtual receivers](../../agent33/PHYSICS_ORIGINAL_VIRTUAL_RECEIVERS_00723e50.tsv) · [Component construction](../../agent33/PHYSICS_VECTOR_CTOR_EXPRESSIONS_00723e50.tsv)

The TPI field lists in all three original PDBs confirm that TFloatIntUnion overlays Float (T_REAL32) and Int (T_ULONG) at byte zero. The retained shared declaration uses these types. [Raw PDB type records](../../agent33/PHYSICS_UNION_TYPES.tsv)

Another 48 builds used the existing named TWO_PI declarations in GFSin and GFCos. The constant was supplied externally, defined before or after the caller, or emitted by the existing shared header. The closest result remained 295/310. [Named rotation scale](../../agent33/PHYSICS_NAMED_ROTATION_SCALE_00723e50.tsv)

The original FableWin C13 map puts the facing getter on line 453, the default vector constructor on 454, the entire angle initializer on 455 and the cross product on 456. Ego_r preserves the same four line assignments apart from eliminating the empty constructor. The donor angle pool holds precisely 0.25 as a double, while both trig wrappers use 6.283185482025146484375. In 324 builds, I represented the quarter turn in degrees, radians and revolutions with direct division, reciprocal multiplication, run-time inlined converters and folded constants. All compiled; none changed the closest 295-byte result. [Original source lines](../../agent33/ORIGINAL_PRIMARY_SOURCE_LINES.tsv) · [Angle-unit builds](../../agent33/PHYSICS_ORIGINAL_ANGLE_UNITS_00723e50.tsv)

The donor lexical records place the two direction vectors, facing, and normal argument at function scope. The vector is packed and contains three consecutive T_REAL32 fields. Moving the definitions of the four genuine inline math helpers before or after the primary across 120 builds kept the best 295/310 aligned bytes. Eighteen compiler memory-model and inlining checks kept the same result. [Lexical scopes](../../agent33/ORIGINAL_PRIMARY_BLOCKS.tsv) · [Member layouts](../../agent33/ORIGINAL_PRIMARY_MEMBER_LAYOUT.tsv) · [Helper declarations](../../agent33/PHYSICS_MATH_DECLARATION_ORDER_00723e50.tsv) · [Compiler options](../../agent33/RTM_VOLATILITY_MODEL_00723e50.tsv)

The FableWin GFSin and GFCos bodies call double-precision sin and cos directly through the MSVCR100D imports. Using the same double calls with an ordinary local result in each wrapper makes VC7.1 reproduce the full native prefix through +0xdb. The CRT C++ sinl and cosl inline wrappers also produce this prefix. Only the independent integer address calculations and the pop of EDI move across the last Newton multiplies and the first vector load. Grouping the Newton product extends the matching prefix through +0xdf. The source and disassembly of the first configuration are in compatibility/crt-normalization. [Original imports](../../agent33/PHYSICS_ORIGINAL_TRIG_IMPORTS.tsv) · [Native and candidate disassembly](compatibility/crt-normalization/INSTRUCTIONS.tsv) · [Direct double-call builds](../../agent33/PHYSICS_TRIG_NATIVE_DOUBLE_PATHS_00723e50.tsv) · [Newton builds](../../agent33/PHYSICS_LONG_CRT_NEWTON_00723e50.tsv) · [Vector scaling](../../agent33/PHYSICS_LONG_CRT_VECTOR_SCALE_00723e50.tsv) · [Setter builds](../../agent33/PHYSICS_LONG_CRT_SETTERS_00723e50.tsv)

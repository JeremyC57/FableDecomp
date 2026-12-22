# TREE_BOUNDS_2: own names for two finds, and six rows lose their strong ?Compare_00411570@@YIJPBD0@Z
Ten edited rows. Nothing was compiled for this sheet. Drafts for all ten are in src/.
## A. Two finds and their callers (released by A)
- 00a2adc0 -> find<unsigned long> of map<unsigned long, CCountedPointer<C3DAnimation2> > (C3DAnimationInfo::CAnimationData::Animations).
- 004c3760 -> find<void*> of map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry> (CTCGraphicAppearance::MeshEffects).
- Form of both: landed 0069cf90. Their names differ from each other and from those of 00513420 and 008839e0, and no landed row defines or binds them.
- Callers 00a26c60 and 004bfe20: the local tree model with its strong find leaves, the shared std::map comes in.
  They do NOT get a pure declaration. Both rows record that the bytes need the find's body in view, so the drafts use FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE (device of landed 00881a40): a pick-any copy under the home's name, no strong definition.
  Second choice: ..._FIND_MEMBER_TEMPLATE_DECL (a real declaration); expect a DIFFER with it.
### Evidence for CCountedPointer<C3DAnimation2> (A asked for a second fact besides the caller's model)
- Exe: 00a26ad0 allocates 0x7c bytes, runs 00a4ee10 (landed as the C3DAnimation2 constructor) on them, and stores the counted pointer through operator[] 00a2d810 on the same map (+0x1c of the data that GetAnimation reads). On assignment it releases the old value through count, delete function and data, the CCountedPointer block.
- Exe: _M_insert 00a2c4e0 allocates 0x1c-byte nodes: 16 + key 4 + element 8. The key is compared unsigned (jb / jae).
- Ego_r layout: CAnimationData.Animations at +28 (0x1c) has exactly this map type. FableWin.pdb has the find of this map.
- So the type is proven; no descriptive line is needed.
## B. Six rows with the strong compare
- 008d19a0 008d1fd0 008d2bb0 008d2d90 008d2f80 (CGameScriptThing::MsgIs...): the local string model goes, the four defines and the include of landed 008d29c0 come in. The rest of the text is untouched.
  The form is 008d29c0 and not 00475861: same function family in speed code, same local model before its conversion.
- 00787f29 (CTCMeleeTrap::InitialiseStrikeAnimation, size code): shared string model. It also holds a strong ??8?$CBasicString@D@@QBE_NABV0@@Z (home 004a93c0); the draft makes both pick-any.
  The body of operator== must stay visible and not inlined: retail calls 004a93c0 four times and keeps the string block in esi across the calls (read).
  The last line `#pragma optimize("", on)` is needed: a template instance is compiled in the mode at the end of the unit, and both homes are speed code.
  If the block order moves, take src/fallback/00787f29.cpp: local model kept (one row only), both functions as template members.
## Tables, tests, compare
- tables.tsv: two self lines, three stale stand-in bindings. The erase(iterator) of 004bfe20 gets its STLport name, which no row has; A's alias table resolves it to 004c4c70.
- The tests of the ten rows carry their own models and do not include the row source: no change.
- New pick-any copies: compare them with the homes (compare.tsv).
## Order and claims
- With TREE_BOUNDS (0047547d 004754c6 00475d07 00475d50) no strong ?Compare_00411570@@YIJPBD0@Z is left in rebuild/src/compiled or rebuild/include (searched). The two sheets do not depend on each other.
- With TREE_BOUNDS (00513420 008839e0) no row keeps ?find@CRetailTree_ulongkey@@QAE?AUiterator@1@ABK@Z.
- HDR_STRINGEQ lists the five 008d rows and CARRY lists 004bfe20, both without an edit. All ten rows are claimed by B.

CHECKED AT 5af3fec296
STATUS: READY TO TRY (part A: each home with its caller; the six rows of part B are independent)
NOTE 16:00 (main): for 004c3760 / 004bfe20 the protected struct CMeshEffectPriorityEntry is readable with B4's opt-in FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PUBLIC (kit B_SH_TREEIT_1, engine/NGraphicAppearance_CTCGraphicAppearance.h). Use it instead of a helper class; build after that kit has landed.

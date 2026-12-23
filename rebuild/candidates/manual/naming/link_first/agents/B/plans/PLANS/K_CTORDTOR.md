# K_CTORDTOR BASE CLASS CONSTRUCTORS AND DESTRUCTORS: READY, 2 rows; graded and tested 2026-12-23 (SR29)

Closes no name alone. It gives the right names to the two rows of the group that are B's; the addresses 0099a2e0 and 0099a380 stay split because of rows of account C (block below).

**0099a2e0 = `??1CBaseClass@@UAE@XZ`.** 004c3d30 had its own classes; its unused copy of `??_GC3DOrientationInterpolator` called ??1C3DOrientationInterpolator, where the home 004c2130 calls ~CBaseClass directly (the class has no destructor text of its own). The row takes the shared interpolator headers now. Every copy it emits equals its home: 004c2df0 004c2e90 004c3cd0 004c3d10 004c20f0 004c2130.

**0099a380 = `??0CBaseObject@@IAE@XZ`.** 0065ee66 called it ??0CVillageTask. The row takes engine/CVillageTaskPatrol.h now; the constructor of CVillageTaskBase (home 00658301) is expanded in retail. Its unused copies equal their homes (00658301, 0048a4f0) or the copies of the landed 0065ef94.

**00ce7670 and 00d30030 need no edit.** Question was: inlined or a folded copy? Neither. CScriptGameResourceObjectBase's constructor is a function of its own at 006e7a60, and it calls 0099a380. Retail calls 006e7a60 at 00cee967, 00d315ec and 00d3173e, and these rows bind it there under its right name. Only the unused copy of the movie class's constructor (home 006e7b60, 26 bytes) calls 006e7a60 where the home calls 0099a380. The two rows need that constructor declared only, so that the used call stays a call; I did not try to cure the unused copy.

**0099ec30 and 009d49b0 need no kit here.** The caller 005dcf70 is in K1_3 with both right names (src1/005dcf70.cpp). 009d49b0 closes with it. 0099ec30 has 51 other rows with private string classes, all claimed by other plans.

**For account C** (names to bind)
- 0099a2e0: `??1CBaseClass@@UAE@XZ`.
  - 00bd6b90 and 00bd6df0: only unused copies are wrong, `??_GC3DOrientationInterpolator@@UAEPAXI@Z` (home 004c2130) and the destructors of CEngineInternalPrimitiveAnimatedMesh / 2DAnimatedMesh. Take engine/C3DOrientationInterpolator.h with FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR (and _GENERATED_COPY_PASS23); for the other interpolators the define list of src4/004c3d30.cpp gives copies equal to the homes.
  - These two do not keep the address split. 14 rows do, all in C_BASEDTOR: 00a006e0 00ba7f40 004c7000 004cb780 005d9f50 006953c0 006954d0 00695540 006955b0 006e1ad0 007a6be0 00aab9a0 00aacf70 00aad0d0.
- 0099a380: `??0CBaseObject@@IAE@XZ`, instead of ScriptResource::InitializeCBaseObject in 00d408b0 00e11bb0 00e4a060 00ec46b0. The first is released by B and has no claim; the other three are in C_BASEDTOR. With these four and 0065ee66 the address closes.

Rows (2):

- 004c3d30 `<plans>/src4/004c3d30.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0065ee66 `<plans>/src4/0065ee66.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (0): .

Lines table: `<plans>/K_CTORDTOR_lines.tsv` (2 self, 2 source, 2 test, 2 call, 2 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.

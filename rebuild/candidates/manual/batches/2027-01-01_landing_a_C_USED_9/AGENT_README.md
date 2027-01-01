# C_USED_9: ten rows no longer bring copies that do less than Fable.exe, or something else

10 rows change their source, all proven by the builder on 98baed9722. Their own functions were equal before and still are. What changes are other functions in their objects, under the names of real ones. Except for `GetFadeAlpha`, nothing in the objects calls the faulty copies, but a plain link that meets such an object before the home takes the wrong copy for the whole program. No header changes and no compiler flag changes.

## The faults

| Row | At the head | Now |
|---|---|---|
| 0x00436D30 `CEngineManager` constructor | the deleting destructor 0x00437020 frees neither the engine list nor the changed areas | `~CEngineManager` is declared; the copy is equal |
| 0x00EA76E0 `CV_MazeResearchScript` constructor | the deleting destructor 0x00EA86C0 leaves out the map at +0x58 | the class of engine/CV_MazeResearchScript.h with the real map, through the switch that the header already has for this constructor; the copy is equal |
| 0x009B8CA0 `sort_heap` of the definition classes | `~CDefClassInfo` 0x009B5D50 does not free the name | `~CCharString` is declared; the copy is equal |
| 0x007100A0 `for_each` over the anim sets | `CAnimSet::SetAlpha` 0x0070BFC0 takes any value; the limit to 0..1 stands in the functor | the limit stands in `SetAlpha`; the copy is equal |
| 0x006421C0, 0x006421F0 (`TransferIn`, `TransferOut` of a colour) | `CRGBColour()` 0x004048E0 sets opaque black, Fable.exe's sets nothing | the copy is gone: the rows use the class of engine/CRGBColour.h, and the default value comes from the constructor of `CPersistTraits<CRGBColour>` |
| 0x00B814B0, 0x00B81640 (`Render` of the cloth meshes) | the local `CMatrix3x4::operator*(const C3DVector&)` calculates something else than 0x00A56530: rows instead of columns, and with the translation | the copy is gone; the row uses `TransformPoint` of engine/CMatrix3x4.h |
| 0x00AED2F0 `CParticleEmitter::IsVisible` | `GetFadeAlpha` 0x00AECD70 is a stand-in with invented arithmetic that changes no result; the row calls it | the real body; the copy is equal |
| 0x00AECD70 `CParticleEmitter::GetFadeAlpha` | right, but strong, as the stand-in was | thin row of 0x00AED2F0, equal |

## Names and evidence

- **GetFadeAlpha** is defined in its class (FableWin.pdb, particle_emitter.hpp lines 122 to 139). With the real body as `inline`, VC7.1 gives Fable.exe's code for `IsVisible` without the stand-in. Ego_r.pdb has both functions in particle_emitter.obj. 0x00AECD70 goes from strong to pick-any: HOME_CHANGE.tsv.
- **TransformPoint(const C3DVector&, C3DVector&) const** is in FableWin.pdb, and the body in the shared header is the sum that Fable.exe has in place in both rows. The member `operator*` keeps its name at 0x00A56530.
- **CPersistTraits<CRGBColour>()** and **CRGBColour(r, g, b)** are in FableWin.pdb. Fable.exe has both in place only, so I cannot prove which constructor of the colour is called; the one with four values gives the same bytes.
- **The local `CPersistTraits` stays in 0x006421C0 and 0x006421F0.** Cure tried: the class of engine/CPersistTraits.h. Its default constructor for a colour sets nothing, while Fable.exe stores 0, 0, 0, 255 in place before the call; 0x006421F0 is then not equal. The cure is a switch in that header, which this kit may not add.

## Open work

- 0x00B814B0 and 0x00B81640 both still define `CalculateFadeOut` 0x00B806E0 strongly, as the home does (the same at the head; 2 of the 3 HEAD debt lines of the strong-definition check). That is one of the two LNK2005 lines of OWNLINK below; the other is `IsVisible`, which the thin row 0x00AECD70 brings through its unit.
- 0x007D0A40 (LEFT.tsv, not in this kit): its two unused copies `Transfer<long>` 0x004110B0 and `Transfer<float>` 0x004107E0 are not those of Fable.exe. I tried the one-argument function of the shared headers; the row is then not equal. It goes on the list of the ten Transfer rows of C_USED_4.

## Tests

- **0x00AED2F0:** its test carries a copy of the source and got the real `GetFadeAlpha` too. Nothing it checks has changed.
- **No other test changes.** Every copy that the kit keeps is byte for byte the home's, and the others are gone (logs/copies.txt). No test was written that fails on the head's objects: for the cured copies (two deleting destructors, a destructor, `SetAlpha`) the proof is that their bytes and call targets equal the home's. 0x00AECD70 keeps its landed test, listed in MODEL_TESTS.tsv: it runs a model and not the object.

## Checks

```
build: 10 rows proven, 0 renames, 10 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 10 row objects, 24 self hits compiled, 0 clashes, 3 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_9: 10 owner objects: new rc=145 LNK2005/LNK1169 lines=2; HEAD rc=145 LNK2005/LNK1169 lines=3; gained 0
CALLTARGETS C_USED_9: 45 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 10 / 10 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_9 10 rows, 0 not PASS
PKGATE C_USED_9 PASS
KIT_C_USED_9_PRECHECK_PASS
```

- home_change.py, both modes: one row changed from strong to pick-any (0x00AECD70), as stated in HOME_CHANGE.tsv.
- logs/copies.txt has every function of the objects that changed or is not equal to its home.
- Stage hash 093f2476fc0b7ac108472b6b15c0239da2898cd9 (11 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: ten rows no longer bring helpers that do less than Fable.exe, or something else`
- Body: `The objects of these rows carried copies of other functions that were wrong: two deleting destructors and one destructor that freed too little, an alpha setter without its limits, a colour constructor that set a colour, and a matrix product under the name of another one. Nothing ran them, but a plain link could have taken them for the whole program. They are gone now or equal. The fade of a particle emitter is the real function and no stand-in any more.`

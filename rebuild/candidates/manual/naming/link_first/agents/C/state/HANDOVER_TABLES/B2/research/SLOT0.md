# Slot 0 of the script classes: when the script file calls a destructor and when it expands it (D1, 2026-12-27)

Measured on Fable.exe with `research/slot0scan.py` (output `research/slot0.tsv`) and on trial objects under `research/slot0/`, tree at 4f868dd7c4. Handle = `CScriptGameResourceObjectScriptedThingBase`, movie = `CScriptGameResourceObjectMovieBase`, thing = `CScriptThing`.

## 1. What Fable.exe does

All script functions stand in one object in FableWin.pdb, `register_scripts.obj`; in Fable.exe they lie between 0x00CD4000 and 0x00F40000.

| Class | Destructor / deleting destructor | Functions that call it | expand it | do both |
|---|---|---|---|---|
| handle | 0x007E74D0 / 0x007E7520 | 428 | 72 | 62 |
| movie | 0x006E7B80 / 0x006E7BD0 | 249 | 174 | 84 |
| thing | 0x004AA840 / 0x004AB170 | 970 | 407 | 290 |

("expand" is read from the store of the class table followed by the call of the base destructor; it can miss or add single places.)

**The choice depends on whether the file has already written the destructor out.**

| Class | Home | Functions before the home | after it |
|---|---|---|---|
| `CIsThingAlive` | 0x00E241B0 | 193 expand, 1 calls | 166 call; 18 name the table without a call: 11 constructors, 7 `Clone`, no destructor in them |
| `CIsThingConscious` | 0x00EF7AB0 | 61 expand, 1 calls | 14 call; 4 name the table without a call: 2 constructors, 2 `Clone` |

The one caller before each home (0x00E20600, 0x00EF7800) is the function that made the compiler write the copy. The movie class shows the same: 45 functions expand it, then 0x00D32630 calls it for the first time; behind that both forms occur. The earlier count of 19 for `CIsThingAlive` included the home itself.

The order is also other than ours: in the script file a function stands before the inline functions it needs (0x00CDF080 `Main`, then `operator()`, `Clone` and the deleting destructor of its predicate). In our one-row files the compiler writes the inline functions first. No flag or file size that I tried turns the order round (PCH, /Zi, /Z7, /O1, /Ob1, /Gy-, /GS, /EHsc, 31 internal /d2 options, up to 16,500 extra functions, 12 MB object). Only `/d2optref` does, and that option belongs to link-time code generation, which Fable.exe does not have. **Not known:** what gives retail's order.

## 2. What the header showed

An inline destructor (compiler-made for the handle and the movie) that the compiler may expand or call. It was not "declared only": with the declaration alone the deleting destructor of the same object has 30 or 46 bytes, never the 87 of the home.

The wrong slot 0 is our own doing. The rows define `FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR` because their function calls the destructor. VC7.1 calls it in most of them without that line too.

## 3. The proven form for the handle: take the switch out

**One row, 0x00DC7490** (`CSecretPassageKeeperFriend::Main`), landed text minus that one `#define`: own function equal to Fable.exe, `??_GCScriptGameResourceObjectScriptedThingBase` 87 bytes like the home, `vtgate2.py` from GATE2 BAD to GATE2 OK, no new copy that differs, no flag, no pragma.

The same edit tried on all 205 landed rows with the switch (trial objects only):

| Result | Rows |
|---|---|
| own function equal | 192 |
| of these, the object holds the handle's deleting destructor, now with 87 bytes | 71 |
| of these 71, no new differing copy and all tables as Fable.exe | 38 |
| own function changes, keep the switch for now | 13 (one, 0x008AA7E0, has no comparable function at HEAD) |

From the list of kit 5, 0x00DFB320, 0x00D1E3E0 and 0x00DA9C70 (on the shared headers) are equal without the switch, with slot 0 right.

## 4. Movie and thing

- **Movie:** the same edit with `..MOVIEBASE_OUTOFLINE_DTOR` on its 140 rows: own function equal in 134. These objects do not hold the movie's table, so it cures no slot 0 there. The rows with a wrong movie slot 0 need another form: their function calls both 0x006E7B80 and the pointer's destructor 0x006E7AB0, that is, it expands the destructor by one level. Not solved.
- **Thing:** with the inline `~CScriptThing` in the row, `??_GCScriptThing` is right, but `Main` calls the predicate's destructor where Fable.exe expands it. `inline_depth(0)` around the body of the predicate's destructor cures the function (0x00DC7100), at the price of a used `??_GCIsThingConscious` with 46 bytes for 45. Not good enough as it stands.

## 5. Proposal

1. One kit for the handle: the rows of the 71 whose object gets better and gains no differing copy, one line out per row, in groups of at most 80. The other 121 equal rows can follow or stay; their tables do not depend on it.
2. Kit 5 on the shared headers without the switch where the function stays equal.
3. The 13 rows keep the switch until their calls are understood. The movie goes on as research.

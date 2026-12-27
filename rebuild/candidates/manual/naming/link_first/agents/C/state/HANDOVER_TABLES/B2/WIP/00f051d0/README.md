# 0x00F051D0 CAT_Phase3Guard::Main: closed, stays as at HEAD

`00f051d0.cpp` is the text of the debug build (FableWin) on the shared headers. Its one loop header is the macro form the debug build shows; the function has no inline_depth line.

| Compile | What was different | Own function (Fable.exe: 1,224) |
|---|---|---|
| 1 | copy constructor of CScriptThing written out inline; vector AllGuards, which is wrong: +0xa8 is AllBandits | 1,240 |
| 2 | implicit copy constructor (compiler-generated in Ego_r.pdb and FableWin.pdb), AllBandits; the file here | 1,240 |
| 3 | as 2, with FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY and FABLE_RETAIL_CPREDICATEBASE_NOVTABLE | 1,224, equal |
| 4 | as 2, with __forceinline on the CIsThingAlive constructor, no pragma | 1,240 |

- Form 3 is not allowed: the first switch brings a new inline_depth into the row. It was a measurement only.
- The open place is the filter at the head: Fable.exe calls the copy constructor of CScriptThing (0x004ABE90) at 0x00F051E9, inside the expanded CIsThingAlive constructor, and expands the same copy at the by-value arguments further down. VC7.1 expands both. In compile 1 its inliner gives the nested copy 28 against a limit of 74.
- Form 3 differs from form 2 only in how that constructor is expanded, and is equal; so the rest of the text is right, exits included.
- Used copies that differ from their homes: 1 in forms 3 and 4 (`??_GCIsThingAlive`, 30 bytes for 45), 3 at HEAD (also `?IsAlive@CScriptThing` 0x004AB130 and `??_GCScriptGameResourceObjectScriptedThingBase` 0x007E7520). Not counted for forms 1 and 2. No new one in any form.
- No natural form is known for the call. The same call stands in several hundred script functions, so a cure would serve them too.

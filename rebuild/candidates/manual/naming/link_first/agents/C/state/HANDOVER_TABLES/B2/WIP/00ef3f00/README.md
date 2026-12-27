# 0x00EF3F00 CLeader::Main: own function equal on the shared headers, but one used copy newly wrong; stays as at HEAD

| Form | Own function (Fable.exe: 547) | Used copies that differ |
|---|---|---|
| HEAD: local classes without destructors, every exit destroys them by hand | 547, equal | none |
| text of the debug build, natural | 544: `~CIsThingConscious` is called, Fable.exe expands it | `??_GCIsThingConscious` 30 bytes for 45 |
| the same with /d2inlT and /d2inlS, 202 values | none equal | not counted |
| the same with `inline_depth(0)` round the definition of `~CIsThingConscious` and FABLE_RETAIL_CPREDICATEBASE_NOVTABLE (the file here) | 547, equal | `??_GCIsThingConscious` 39 for 45 (home 0x00CDDB10), new |

- Without the novtable switch the region would leave a call of `~CPredicateBase` in the function (seen in 0x00DA4E30, not compiled here).
- The exits need no device: the macro loop of the debug build gives them.

# B_LHNET_1: the HTTP string functions of LHNetworkLib are defined once, on the shared classes

Account B link-first kit (B6). Built at afa6ec796c. Gated at 03c89711fd. Three headers with add-only opt-ins.

**Problem.** `toLowerCase`, `StartsWith`, `GetHeader` and `AddHeader` had strong second bodies in up to six other rows, mostly with other bytes than their homes, because those rows carried their own copies of STLport's string and vector. `toLowerCase` 0x0083EBD0 and `basic_string<char>::find` 0x00841790 stood under a `struct char_traits` spelling (U) that MSVCP71.dll exports; STLport's char_traits is a class (V). `reserve` 0x00777DB0 and `search` 0x00567120 stood under stand-ins.

**Fix.**

| Row | Now |
|---|---|
| 0x0083EBD0 | `LHNetworkLib::toLowerCase` under V; its file holds sixteen functions of LHHttp.obj |
| 0x00841790 | `std::basic_string<char>::find(const char*, size_type)` under V |
| 0x00777DB0 | `std::basic_string<char>::reserve` (was a non-template basic_string) |
| 0x00567120 | `std::search` with `_Eq_traits<char_traits<char> >` (was `char_traits_char`); 18 landed rows already define this name |
| 0x0083EA10, 0x0083ECF0, 0x0083EE10, 0x0083F420, 0x0083F650, 0x0083F8B0, 0x0083F980, 0x0083FBC0, 0x0083FC00, 0x0083FCE0, 0x0083FF80, 0x008400B0, 0x008405F0, 0x00840740, 0x00840B60 | names unchanged; the rows include the file of 0x0083EBD0 |
| 0x008410D0 (`~LHHttp2`) | name unchanged; its own file, no second copy of `LHHttpHeaders::Reset` any more |

**One file for LHHttp.obj.** Ego_r.pdb and FableWin.pdb name the same object, LHHttp.obj, for these sixteen functions. Five of them (0x0083F420, 0x0083F650, 0x0083FCE0, 0x008400B0, 0x00840B60) match only when the compiler sees the bodies of the functions they call, though nothing is expanded in line; with declarations they have other bytes (427 against 403, 461 against 443, 685 against 661, 1349 against 1334, 1109 against 1000). So homes and callers stand in one file, in the address order of Fable.exe: ~LHHttpDocumentParts, toLowerCase, toUpperCase, StartsWith, ParseLocationData, GetHeader, SendRawData, ResetRequest, LHHttpHeaders::Reset, AddHeader, GetHeaderString, LHHttp2::Reset, PrepareRequest, SendRequestAsync, ReceiveHeaderAsync, LHHttp2::GetHeader. The file of 0x0083EBD0 holds them and the fifteen other rows include it (OPTION_S.tsv). Every one of the sixteen homes stays strong. `~LHHttpDocumentParts` and `LHHttpHeaders::Reset` are defined there and no longer in line in the class, so the pick-any copies that 0x00840740 (both), 0x008405F0 and 0x0083FF80 (Reset) held beside the strong homes at HEAD are gone, and so are the strong second bodies of SendRawData and ResetRequest in 0x008405F0. The file needs no pragma and no emitting helper.

**0x008410D0 stays outside the file.** It needs the user destructor of LHHttpHeaders in the class, and with that every object of the file would hold an unused copy of it that differs from 0x00569C30 (forced inline too). The row keeps its own file. There a nested opt-in writes the two statements of Reset into that destructor and only declares Reset (Fidelity: scaffolding, not retail; the PDBs show a call of Reset). With the body of Reset in the class, plain or forced inline, the row leaves an unused copy of it beside the strong home 0x0083FBC0.

**Flags.** The file is compiled with /GS, because 0x008400B0 and 0x00840740 check a security cookie (they had /GS at HEAD). The other fourteen rows take the flag too, so that all sixteen objects are the same; their own bytes do not depend on it. 0x0083EBD0 loses /Gr: its functions say `__fastcall` themselves. 0x0083F650 loses /d2inlS11, see below. CATALOG_EDITS.tsv has the lines.

All twenty rows stand on the shared headers; the local string, vector and LHHttp models of eight of them are gone. Names: both PDBs for the LHNetworkLib functions; the STLport members by the shared headers and the names their callers bind.

**0x0083F650 needs no flag.** The row had `/d2inlS11`. That flag is not retail's: GetHeader has a test in front of its loop (`it = begin(); if (it != end()) { for (; it != end(); ++it) ...`). Written so, the row matches without it. With the flag its copies of toLowerCase, StartsWith, substr and the range initialise differed from retail (292, 140, 98 and 101 bytes; retail 281, 194, 86 and 90); without it all are retail's bytes. At HEAD 0x0083FCE0 and 0x00840B60 had strong second bodies of GetHeader with 497 and 562 bytes; the home has 443.

**Headers.** All off by default.
- stlport/fable_string.h, stlport/fable_string_bodies.h: `FABLE_RETAIL_STLP_STRING_APPEND_RETAIL` gives append and assign retail's form. char_traits::copy is STLport 4.6.2's guarded memcpy (next paragraph); assign ends with erase(); `uninitialized_copy(const char*, ...)` is forced in line. Evidence for the last: retail's append 0x00567400 (281 bytes) contains the three memmove calls of the three copies and no call of uninitialized_copy; the landed row 0x00567400 has the same helper forced in line. With plain `inline` the copies had 252 bytes.
- stlport/fable_string_bodies.h: `FABLE_RETAIL_STLP_STRING_RESERVE_RETAIL` is the text of the landed 0x00777DB0: retail tests max_size() first and has no capacity test.
- engine/LHHttp2.h: `FABLE_RETAIL_LHHTTP2_UNIT` declares `~LHHttpDocumentParts` and `LHHttpHeaders::Reset` only; the one file of LHHttp.obj sets it and defines both. `FABLE_RETAIL_LHHTTP2_DTOR_RESET_EXPANDED` (0x008410D0): see above.

**char_traits<char>::copy is `__fastcall` under the opt-in.** The PDB tables in ghidra_out know this function only as `__cdecl` (`?copy@?$char_traits@D@std@@SAPADPADPBDI@Z`), and that is the landed 0x00564D50, whose arguments are on the stack. The file needs `copy` only expanded in line; as `__cdecl` it would add a pick-any copy beside the strong home 0x00564D50. Evidence that this unit is built with /Gr: both PDBs give `toLowerCase` and `StartsWith`, plain functions of the same namespace, as `__fastcall`. The `__fastcall` spelling `?copy@?$char_traits@D@std@@SIPADPADPBDI@Z` itself is in no PDB. No landed object defines or binds it. In this kit it is defined, with equal bytes, in the sixteen objects of the file; no code refers to those copies (the only relocation is the frame record in .debug$F).

**Nothing changes with the opt-ins off.** No source, header or test at HEAD defines one of the four macros. None of the three headers uses `__LINE__` or `#line`; the static asserts of engine/LHHttp2.h carry fixed numbers (FABLE_STATIC_ASSERT_AT). 26,348 landed rows have stlport/fable_string.h in their include closure and 40 stlport/fable_string_bodies.h. With the lines of the four macros taken out as a preprocessor does, each header has the same tokens as HEAD's, so no includer can see a difference, whatever else it defines (INCPROOF.txt).

**Home changes.** Strong to pick-any. Homes: 0x00777DB0 (`basic_string<char>::reserve`), a member of a class template. The other homes keep their kind. At HEAD 0x0083EE10, 0x0083F420, 0x0083F650, 0x0083FCE0, 0x00840740, 0x008400B0 and 0x00840B60 held strong second definitions of toLowerCase, StartsWith, GetHeader or AddHeader, and 0x008405F0 of SendRawData and ResetRequest; now these rows are thin rows of the one file.

**Copies.** Used differing copies in the kit rows, HEAD and now: 0x0083F420 4 and 0, 0x0083F650 4 and 0, 0x0083FCE0 7 and 0, 0x00840740 6 and 0, 0x00840B60 4 and 0, 0x008400B0 5 and 0. Every other row had none and has none. One unused differing copy is left, as at HEAD: 0x00569C30 (`~LHHttpHeaders`) in 0x008410D0.
Outside the kit the names it gives stand in 19 landed objects, all equal to the home (OUTDIFF.txt): `search` in 0x0055E040, 0x0055E180, 0x0055E2C0, 0x0055ECB0, 0x0055F090, 0x0055F140, 0x0055F710, 0x0055FB80, 0x00560920, 0x00560BB0, 0x00560D00, 0x00561450, 0x005615C0, 0x00561980, 0x005621B0, 0x00562E70, 0x00563480, 0x00569C30; `reserve` in 0x007748E0. toLowerCase, StartsWith, GetHeader, AddHeader and find stand in no landed object outside the kit.

**Names shared with MSVCP71.dll and MSVCR71.dll.** All external names of the twenty objects were compared with VC7.1's msvcprt.lib and msvcrt.lib. Undefined: C runtime functions and operator delete only. Defined: no name of a U string any more. Five static members of `char_traits<char>` (assign, compare, eq, length, move) keep a name the DLL has too, since the mangling of a static member does not carry class or struct; they are expanded in line everywhere, are defined in the objects and are never undefined.

**Test.** 0x00567120, 0x00777DB0, 0x0083EA10, 0x0083EBD0, 0x0083ECF0, 0x0083EE10, 0x0083F420, 0x0083F650, 0x0083F8B0, 0x0083F980, 0x0083FBC0, 0x0083FC00, 0x0083FCE0, 0x0083FF80, 0x008405F0, 0x00840B60 and 0x00841790 have new tests that run the row's own function; the old ones checked a model of it. The new tests of the rows of the file define the outside names the other functions of the file refer to (the default user agent line, four LSocket members, the LAddress constructor, ResetDocumentParts) and a stub of vector<char>::_M_fill_insert. 0x008400B0, 0x00840740 and 0x008410D0 keep their tests, which check a model. All twenty pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Local models.** The kit adds none and no row keeps a local class that has a shared header.

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00561450 0x005615C0 0x00561DC0 0x00562E70.

**Left.**
- 0x008410D0 holds a pick-any copy of `LHHttp2::Close` beside its strong home 0x00840070, as at HEAD.
- 0x00569E30 (vector<string>::_M_insert_overflow), 0x005672D0 (range initialise) and 0x008F8210 (LSocket::IsReadable) still have a self that differs from the name these rows bind, as at HEAD.
- 0x0083F870 and 0x0083FB20 each hold two used differing copies, of append 0x00567400 (252 bytes, home 281) and _M_assign_dispatch 0x00569140 (78, home 104), as at HEAD; the opt-ins of this kit can cure them.
- engine/LHStringFunctions_bodies.h and engine/LHHttpHeaders_bodies.h have no user any more; both are unchanged and can go with a cleaning kit.

**Moves.** EXPECTED_MOVES.tsv (4).

## Landing
- Queue subject: `land: 20 rows, the HTTP string functions of LHNetworkLib are defined once, in one file, and take STLport's class char_traits, 4 tracker moves`
- Body: `Link-first (account B, B6, kit B_LHNET_1): toLowerCase, StartsWith, GetHeader and AddHeader lose their strong second bodies: sixteen functions of LHHttp.obj stand in one file; basic_string<char>::find and reserve and std::search take their real names. GetHeader matches without /d2inlS11. Leaves unchanged; add-only opt-ins in stlport/fable_string.h, stlport/fable_string_bodies.h and engine/LHHttp2.h. Built at afa6ec796c.`

**Shared headers.** Each new text stands behind its own new switch; without the switch nothing changes.
- `CEngineInternalPrimitiveBase.h`: `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE_PRIVATE` makes the static `CurrentInterpolationInfo` private, as the PDBs have it; `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCURRENTINTERPOLATEINFO_INLINE` gives the body of `SetCurrentInterpolateInfo`.
- `CDisplayManager.h`: `FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS` and `FABLE_RETAIL_CDISPLAYMANAGER_ISVALIDTEXTUREFORMAT` declare one member function each. The PDBs have `InitVirtualPixels` as private; its landed row 0x009BE980 and the caller 0x009C0E50 (C) spell it public, so the declaration does too. One correction for all of them can follow.

**Copies that the objects did not have at HEAD** (each object compared with its HEAD object). They are inline functions of the shared classes that the rows use now, all pick-any. Those with a home in Fable.exe were compared with it byte by byte, all equal: `CBasicString<char>::operator==` 0x004A93C0 and 0x004115A0, `Compare` 0x00411570, `CCharString::GetLength` 0x00403A00 and `GetAsCharArray` 0x00403A10, `~vector<CScriptThing>` 0x008AC970, `vector<CScriptThing>::operator[]` 0x00CD1FB1, `IsBulletTimeActive` 0x00419680, `SetCurrentInterpolateInfo` 0x00B31D10. The others have no home: accessors, and parts of the STLport vector.

**Tests.** The tests of 0x009BF160 and 0x009BF220 link the row's object, so their class has the original name now; their checks are unchanged. The other tests are as they were.

**Other names.** The names of `g_EmptyCString` 0x0143BB3C, `CODA_Buffers` 0x0143BC00 and `CODA` 0x0143BB58 are the landed names of their initializer rows; the kit does not judge them.

## Left out
- 0x00AE8810 still calls 0x00998570 by the helper name `GetRelativePathName`; the PDBs have `CAFile::GetRelativeFilePath`. That needs a new line in `CAFile.h`; it goes into the next kit, which changes this header anyway.
- 0x0122AAA0 (exit destructor of `CNavigatorExternalInterface::AgentLists`): its initializer 0x01224320 defines the list with a stand-in type. Both go together with the right type into a later kit.
- 0x00DCDF60 0x00E3AC70 0x00F058D0: equal only when `Compare` is kept out of line, and then their copy of `operator==(const char*)` differs from the home 0x004115A0.
- 0x00D1CAC0: with the shared vector the function comes out different.
- 0x004316CF 0x004636CF: need `operator<` of the string class in the shared header.

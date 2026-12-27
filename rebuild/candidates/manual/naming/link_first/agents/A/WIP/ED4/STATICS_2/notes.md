**Shared headers.** `CAFile.h`: new switch `FABLE_RETAIL_CAFILE_DEBUGREADONLYDRIVES` (private static). `CCRCSymbolMap.h`: new switch `FABLE_RETAIL_CCRCSYMBOLMAP_CTOR` (constructor and destructor, out of line). Without the switches nothing changes. The claim of `CAFile.h` stays with C.

**Two functions with the same bytes.** 0x0099A020 is `~_Rb_tree`, 0x0099A0F0 is `~set`: each stands next to the constructor of its class.

**New local classes.** `NProfileTimer::CProfilingInfo` (4 rows; Ego_r.pdb: 16 bytes) and `LHNetworkLib::LSocketServer` (0x01221840, only the static member): no shared header has them.

## Left out
- 0x006CDD50 and 0x006CE670 (C) use `AgentLists` with their own list types.
- 0x00769270: its pair is 16 bytes (long, bool, CCharString, long); a pair with the PDB's `CProfilingInfo` (16 bytes, a double at the end) is 24. So the type in its name is wrong, and the right one is not known.

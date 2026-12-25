- 0x009C3A60 and 0x009C3AE0 (B_CALLERNAMES_10) went to CB2, C_R3PLAIN_3 (main, 24 Dec 11:22): leave them out of any CALLERNAMES_10 kit
- engine/CConsoleCommandLine.h: CB4's C_R3HDR_0 adds a switch (FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING); your later C_CONSOLE_1 edits the same header: whoever comes second starts from the landed text (main, 24 Dec 12:14)
- C_CONSOLE_1 (009eb260 009eb590 009ed190 009eea10, three console headers) goes to CB4's C_R3HDR_0 with your patch and README: do not build it (main, 24 Dec 12:24)
- Rows of yours that also stand in another builder's list (main, 24 Dec 12:25); the other one lands first, recut yours on the landed text: 00b6ca10 (C_ENGNAMES_2; CB4 C_R3PLAIN_4), 00f0c140 (C_FILLN_1; CB3 C_STHINGDTOR_2), 00bc14e0 00a8e040 (C_SHADERNAMES_1, C_USENAMES_1; CB2 C_R4NAMES_03), 0099b070 (C_STRINGS; CB2 C_R4NAMES_02), 00aafff0 (C_USENAMES_2; CB2 C_R4NAMES_08), 006f9790 (C_USENAMES_2; CB4 C_R3HDR_0). Check: python3 $S/research/overlap.py

- 2026-12-25: CB4 takes 0098abf0 0098de90 009e1690 00bd9ed0 and engine/CVertexShaderConstantLayoutEmpty.h out of your C_SHADERNAMES_1 and C_ENGNAMES_3 into C_SHADERTAB_1 (tables first). Leave them out when you build those kits.
- 2026-12-25: also 00bdaf60 and 00bdaec0 (C_ENGNAMES_3) go to CB4's C_SHADERTAB_1.

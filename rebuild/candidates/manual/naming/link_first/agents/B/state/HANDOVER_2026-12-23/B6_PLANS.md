# B6: plans never started and open leads (2026-12-23)
Tools: tools_B6/ (LANEROOT stands for the old lane folder of this machine; set env2.txt and env3.txt to your paths). The texts of plans stand in plans/<KIT>/.
Short guide: usedleft.py (used differing copies left), extcure.py (tries `extern template` for each), selfdup.py (outside rows that define a kit name), handgap.py (missing HAND lines), neqpre.py (step 5 on trial objects),
clash6b.py and newself6b.py (strong definitions), labelpre.py, secondtarget.py, leafeqpre.py, unitry3.sh and nh3.sh (trial compiles), mkho.sh (makes an edits.patch), census_callers_1/2.tsv (homes whose callers bind one other name).

| Kit | Rows | What | Where the text stands | Waits for |
|---|---|---|---|---|
| B_BLOCKAGE_1 (k81) | 004ff150 004fab40 004fb160 005a04f7 0059b79a 005199e0 0051a880 | cut from B_CALLERNAMES_6: second strong bodies in 006384b0, 005a94bd and ten rows with an implicit CSwitchableBlockage constructor | plans/B_BLOCKAGE_1, unproven as a kit | B_CALLERNAMES_6 |
| B_COPYTATTOO_1 | 00721f70 00768210 | std::__copy of the tattoo vector | plans/B_COPYTATTOO_1 (FACTS.txt first) | an operator= opt-in |
| B_BANKTREES_2 | see the file | callers outside B_BANKTREES_1 that bind other names; three village tasks 00860750 00860560 00860e20 | plans/B_BANKTREES_2 (list only) | B_BANKTREES_1 |
| K_LIBPK | 00c17400 00c37c90 00c379f0 00c37f10 00c37f20 | see B_LIBPK_1 and research/K_LIBPK | not mine | - |
| B_THINGALIVE_2 | 0047d21c 0047d78b 0062cf90 0064b668 0064d6a8 0064d92a 00659164 0065ac0e 0065b0b4 0065c781 00689df0 00690480 00896a30 007bdd77 | called copies of the alive test (homes 0043dbd0, 007bdd77) | no text; check the calls first | - |
| 00787f29 with 0064dd9a | 2 | names | no text | - |
| set<signed char> selves | 00510da0 00514620 00512aa0 | tree functions under invented owners | no text | B_BANKTREES_1 |

# Leads, not proven unless said
- 009e5120 binds 009e6530 as operator<. 00cacd60 has the self CTexture::Uninitialise although 009f9f70 is the real one. 00477428's self is the vector<void*> copy while two rows bind the vector<float> copy.
- vendor_signatures.tsv: the overloads at 00cab770 and 00cac300 are swapped. definers.py misses rows with a stale index entry or without a self line.
- Wrong selves: 005da7f0 007b3b80 007b4f70 007214a0 00471f97 0057ae53 004eb98f 006f9820 006f9560 00407360 00412970 00675790 006813a0 004da6c8 00612980 00675230 00777db0 006e7fd0 01228bf0 004c74f0 005b6881 00706800 00b98d50 00b98de0 00b99bb0 00b9c650 00b9c710.
- Made-up selves (agree_unverified): 00518b60 005e0f40 007bed10 00a98600 00bd9200 00c52a80. File names that are propagated labels: 009c61b0 0073d770 0073dec0 0078df30 007936c0.
- Callers with another spelling: 0042a34e, 0070b8a0 (plans/B_BANKTREES_2), 0099a300 (about 45 stand-ins, C_CAFILE_1), 01436ea8, 0129aaf4, 004b8050, 0099a2e0, 006e2500 by 006e2550, 00ad3a10 by 00513700, 00adb670 by 00adba40, 0045bc09 by 00625350, 006c77e0 by 006c5a50 006c5f80 00891fa0 00af59a0 006e2570 00af0610 006c6010.
- Second strong bodies at HEAD: 005248b0 0059b79a 005a04f7 005f64dd 00622a00 00626110 006d1e30 0077d5b0 00859ef0 008664f0 00515250 00cbfb7d (seven script helpers) 00c3ff90 (00c3ff70) 005b4eba (00436380); nine rows with a strong GetDef<CThingBaseDef>: 005b43a2 005b4eba 005b5be6 00659164 0071da70 007744a0 00811470 008115a0 008ed1f0.
- SUnprovenImpulse52 in 00c70f80 00c705b0 00c71120 00c70750 is FirFilter's record.
- Landed tests that check only their own model: 00567790 005c2ad8 005c12a1 005c2aa9 005c2831 00a38fe0 00a39010 009e5c30 009e5c60 008400b0 00840740 008410d0 00514b50 00a2def0 00ac7750 00ac96e0 00ac8a60 00ac92c0.
- Unlanded jumps: ~list 004cc850 008fa060 0090b970 009c6b50 009c6bb0 00a16ff0 00a17100; ~map 004df8c6 004df96f 004df98d 004e76f8 004ebac9; ~CLevelScriptBase<T> 00cdd100 to 00cdd150; 005c077a. CCodeSectionManager::GetDebugInfoByIndex (009f0140 to 009f0239) seems to have no row.
- One file for LHHttp.obj could also take 0083ea50 0083eb00 0083efe0 008411d0 0083f5c0 0083f600 0083f870 0083fb20 00840f50. After B_LHNET_1, engine/LHStringFunctions_bodies.h and engine/LHHttpHeaders_bodies.h have no user.
- Compiler: `extern template` of one class-template member is a good cure for a used differing copy; for function and member templates VC7.1 ends in C1001. It can change a strong neighbour in the same object: read those lines too.
- Builder: it writes no LEAFEQ line for rows with unchanged source, drops binder pairs whose new name has an ?A0x hash, and books only copies it counts as gained.

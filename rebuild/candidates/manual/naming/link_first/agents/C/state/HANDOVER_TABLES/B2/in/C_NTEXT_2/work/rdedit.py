"""rdedit.py: README of C_NTEXT_2 on the head e63c4b20 or later: 0094c900 joined, the two bindings that stay, the two outside copies of HEAD. Works on bk2300/readme_ntext2.md, writes ../readme_ntext2.md"""
t=open('bk2300/readme_ntext2.md').read()
def r(a,b,n=1):
    global t
    assert t.count(a)==n,(t.count(a),a); t=t.replace(a,b)
r('# C_NTEXT_2: 93 functions','# C_NTEXT_2: 94 functions')
r('93 changed rows, 24 shared headers','94 changed rows, 24 shared headers')
r('- **Seven rows of the order stay as they are at HEAD,** because rows of other kits hold copies of the same functions with other bytes, and step 6b stops there:','- **Seven rows of the order stay as they are at HEAD,** because landed rows hold copies of the same functions with other bytes, and step 6b stops there (measured on 4c8d6bf941, before C_NCURE_17 and C_NCURE_8 landed; 0x006B6560 again on e63c4b20fd: 3 clashes). The rows, with the kit that has them:')
r('- **Tests: all 93 rows have new tests that link their own object.** No row keeps a model test.','''- **0x0094C900 joins, name only.** It is the last landed caller that had 0x006AEB60 under another signature, `IsRegionFollower(CThing*)`; now it is `IsRegionFollower(const CThing*) const`, as in Ego_r.pdb and FableWin.pdb. Nothing else in its text changes: its eleven own classes stay, though shared headers have the same names, and it keeps its test.
- **Two landed callers outside the kit still use the old name of a home that gets its real name here** (`RESIDUAL_OK.tsv`): 0x006B6560 calls 0x006B6180 as `CThemeChannel::operator=` and has to wait for the cure of its copies (C_NCURE_19); 0x0070D390 calls 0x0070D030 with the made-up `CAnimSetUpdateInfo` and is a row of C_NHARD_2. Until then these two calls would not link.
- **Two copies outside the kit differ from their home, as at HEAD; nothing in their object uses them** (`DIFFCOPY_OK.txt`): the deleting destructor of `pair<CMeshInfo, CEngineTextureMorphSet>` in 0x00707B10, 33 bytes (home 0x005BC277, 31), and `floor(float)` in 0x00C8CB70, 20 bytes (home 0x00689370, 19). The kit does not touch these rows. They show up now because the homes get their real name or become pick-any. 0x00707B10 is a row of C_NCURE_6. In 0x00C8CB70, `ov_bitrate` of libvorbis, Fable.exe calls the imported `floor` directly, so the copy written for the same source does so too.
- **Tests: 93 rows have new tests that link their own object.** 0x0094C900 keeps its landed test, a model that neither links nor includes the source (`MODEL_TESTS.tsv`); an own-object test is open work.''')
r('The 93 texts at HEAD define 421 classes, structures and enums of their own; 317 of them have the name of one in a shared header. Now they define two, and no shared header has either of them (`logs/ld_head.txt`, `logs/ld_src.txt`):','The 94 texts at HEAD define 432 classes, structures and enums of their own; 328 of them have the name of one in a shared header. Now they define thirteen (`logs/ld_head.txt`, `logs/ld_src.txt`): the eleven of 0x0094C900, where only a name changes, and two that no shared header has:')
r('The texts brought 421 classes, structures and enums of their own.','The texts brought 432 classes, structures and enums of their own.')
r('- All 93 rows are equal to Fable.exe','- All 94 rows are equal to Fable.exe')
r('Each test links the object of its row. In the linked programs','Each test but that of 0x0094C900 links the object of its row. In the linked programs')
r('at least one in every row. Ten rows','at least one in each of the 93 rows. Ten rows')
r('With the switches off the text is the same as before for all 5,357 landed rows that read one of 22 of them (`logs/readers.log`) and the 6 that read `EGameEventType.h` (`logs/readers3.log`); six rows differ only in the path that `__FILE__` holds (0x004FB310, 0x005BC1B0, 0x0093B640, 0x0094FDF0, 0x00951FB0, 0x00B4D370).','READERLINE')
r('land: 93 functions of the inventory','land: 94 functions of the inventory')
r('93 rows and 24 headers change','94 rows and 24 headers change')
open('../readme_ntext2.md','w').write(t); import re; print([m for m in re.findall(r'[^\n]{0,30}\b93\b[^\n]{0,30}',t)])

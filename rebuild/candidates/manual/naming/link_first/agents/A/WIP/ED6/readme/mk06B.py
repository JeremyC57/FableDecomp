"""mk06B.py : 06B2.in from 06B.in (the part without 0x005079C0 0x004FDE80 0x00431020)"""
import os
NV,NM=56,51; NC=(153, 52, 44, 57)
D=os.environ['S']+'/keep/ED6/readme/'; t=open(D+'06B.in').read()
def r(a,b):
    global t; assert t.count(a)==1,(t.count(a),a[:80]); t=t.replace(a,b)
def cut(a,b,new):
    global t; i=t.index(a); j=t.index(b,i); t=t[:i]+new+t[j:]
r('# C_ONE_06B: 76 addresses','# C_ONE_06B: 74 addresses'); r('game start, display, player and world map code','game start, display and player code')
r('68 rows with a new text; @@PROVEN@@ rows proven by the builder with the owners it adds. 12 shared headers','65 rows with a new text, and 0x005814C9 with a new test text; @@PROVEN@@ rows proven by the builder with the owners it adds. 11 shared headers')
cut('Cures tried for','- **OPEN WORK, 54 rows keep','''**On top: open work and what needs reading**

- **0x005079C0 `CWorldMap::LoadGameState` and 0x004FDE80 are not in this part,** nor are the addresses 0x0040F8A0 and 0x0051D350, which only they bind under an old name, nor engine/CRegion.h. They need 0x00431020 as a pick-any home first; that comes with 0x00675E20 in C_ONE_06C.
- **0x0043E1C0 has one name now, `ReleaseData`; the line `??1CCountedPointer<CQuestInfoElement>` at this address goes.** Fable.exe calls the address twice, at 0x0064A446 and 0x00655EFD, both times as `ReleaseData` from an expanded destructor.
  - Landed 0x00441140 (not in the kit) and the kit's 0x0064A3ED and 0x00655EEA hold an unused copy of the destructor. All three copies have the 53 bytes at 0x0043E1C0, because `ReleaseData` is expanded in them. NOHOME_BOOK.tsv books the name with `addr:0043e1c0`.
  - Nothing in these three objects refers to the copy (relocations of all their functions read).
  - The builder does not know the booking and writes `rewitness` for the line. TABLE_CHANGES.tsv has `delete` instead, changed by script (logs/tabledel.py), and EXPECTED_MOVES.tsv has the move. Proof: the gate's own orphan_check.py (step 3d), logs/orphan_check.txt: @@ORPH@@
- **Two homes go from strong to pick-any on the MAY list.** Another row of the kit has the same function as an inline copy, which would be two definitions in the link.
  - 0x0043F450, the copy constructor of `CEnginePrimitiveHandle`: compiler-generated (COMPGEN in the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb). The hand-written constructor of HEAD goes; a small use in the row makes VC7.1 write it. 28 bytes. 0x005ED940 and 18 landed objects outside the kit have the same copy, all identical with it (logs/selcmp.txt).
  - 0x004364C0 `CDisplayEngine::GetScreenFadeOutAlpha`: inline in retail (display_engine.hpp line 119 in FableWin.pdb; expanded at 0x004393A0 to 0x004393B0). The row takes the body that engine/CDisplayEngine.h has already. 22 bytes; the copies in 0x00435530 and in landed 0x00439070 are identical.
''')
r('54 rows keep HEAD\'s test','@@MT@@ rows keep HEAD\'s test'); cut(' In 35 rows the object is HEAD','\n- **14 tests run',' @@MTLIST@@')
r('**14 tests run the row\'s own object.** 12 are new:','**13 tests run the row\'s own object.** 11 are new:'); r('0x00487CF0 0x005079C0 0x00647357 0x00647403 0x00ABCF10. In','0x00487CF0 0x00647357 0x00647403 0x00ABCF10. In'); r("HEAD's own-object tests take the new names. 65 wrong variants, each compiled and linked to its test: all 65 fail","HEAD's own-object tests take the new names. @@VAR@@ wrong variants, each compiled and linked to its test: all @@VAR@@ fail")
r('**10 homes go from strong to pick-any** because they are template instances or a deleting destructor now: 0x00431020 0x0040D870','**9 more homes go from strong to pick-any** because they are template instances or a deleting destructor now: 0x0040D870')
r('None needs a MAY line. Entry alignment and section size are unchanged in all 68 rows','None needs a MAY line. Entry alignment and section size are unchanged in all 65 rows')
r('home: 152**','home: @@CN@@**'); r('Fable.exe: 51 (no proof of the name); not found: 43; too short to search: 58.','Fable.exe: @@CF@@ (no proof of the name); not found: @@CX@@; too short to search: @@CS@@.')
r('0x0064A3ED and 0x00655EEA, `~CCountedPointer<CQuestInfoElement>`: 5 bytes. Only HEAD\'s objects of these same rows differ (44 bytes); they expand `ReleaseData` 0x0043E1C0, which retail calls.','0x0064A3ED and 0x00655EEA, `~CCountedPointer<CQuestInfoElement>`: the 53 bytes described above. Only HEAD\'s objects of these same rows differ (44 bytes).')
r('The other 48 addresses have','The other 47 addresses have')
r('## Controls\n','''## Controls

- **A forced expansion, new in 0x0064A3ED and 0x00655EEA:** `template<> FABLE_FORCEINLINE` on `~CCountedPointer<CQuestInfoElement>`, beside `ReleaseData` in a speed region. With it both rows call `ReleaseData` 0x0043E1C0, as Fable.exe does. With plain `inline` they have the same sizes, 99 and 42 bytes, but call the destructor. HEAD has the same kind of control in 0x005079C0.
''')
r(' STLP_VECTOR_RESIZE_VALUE_DECL_ONLY in 0x005079C0 0x00ABCF10;',' STLP_VECTOR_RESIZE_VALUE_DECL_ONLY in 0x00ABCF10;')
r(' CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY in 0x00655EEA (its `~CCountedPointer` 5 / 44).','')
r('need to compile:** 0x00407370 0x0043F450 0x00493617','need to compile:** 0x00407370 0x00493617') if 'need to compile:** 0x00407370' in t else r('needs to compile:** 0x00407370 0x0043F450 0x00493617','needs to compile:** 0x00407370 0x00493617')
cut('- **0x005079C0** has `optimize','- **State at the end','')
r('| engine/CRegion.h | FABLE_RETAIL_CREGION_TRANSFERGAMESTATE: `friend class CWorldMap` and the declaration of TransferGameState |\n','')
r('FABLE_RETAIL_CDISPLAYENGINE_DISPLAYCHANGES, _GETSCREENFADEOUTALPHA','FABLE_RETAIL_CDISPLAYENGINE_DISPLAYCHANGES')
cut('**Deeper than the builder','\n## Checks','@@DEEP@@\n'); r('of the 54 rows above','of the @@MT@@ rows above')
r('land: user profile, game start, player and world map functions keep one name each','land: user profile, game start, display and player functions keep one name each')
r('27 lines in DESCRIPTIVE.tsv','26 lines in DESCRIPTIVE.tsv'); r('The other 47 addresses have','The other 46 addresses have')
r('# C_ONE_06B: 74 addresses','# C_ONE_06B: 73 addresses'); r('65 rows with a new text,','64 rows with a new text,'); r('11 shared headers','10 shared headers'); r('unchanged in all 65 rows','unchanged in all 64 rows')
r('- **0x0043E1C0 has one name now','- **0x00406880 `CUserProfileManager::GetDisplayModes` is not in this part.** It is an ordinary function of user_profile_manager.cpp, and landed 0x004093E0 0x00409B70 0x0040A7F0 0x0040C790 define it strongly as well. A proposal for these rows comes separately.\n- **0x0043E1C0 has one name now')
r('**Two homes go from strong to pick-any on the MAY list.** Another row of the kit has the same function as an inline copy','**Three homes go from strong to pick-any on the MAY list.** Another object has the same function as an inline copy')
r("are identical.\n- **OPEN WORK","are identical.\n  - 0x00493617, the copy constructor of `CSubtitleRenderer::CEmbeddedHighlight`: compiler-generated (COMPGEN in the type records of all three PDBs, no source line in FableWin.pdb). A small use in the row makes VC7.1 write it. 45 bytes; the copies in landed 0x00491AD2, 0x004941F2 and 0x004942C3 are identical and called there.\n- **OPEN WORK")
r(' The copy constructor of `CSubtitleRenderer::CEmbeddedHighlight` 0x00493617 is compiler-generated too; its row writes it out, member by member, under the PDB name.','')
r('needs to compile:** 0x00407370 0x00493617','needs to compile:** 0x00407370'); r('engine/CGame.h, CGamePlayerInterface.h, CSubtitleRenderer.h, CTCInGameMenu.h','engine/CGame.h, CGamePlayerInterface.h, CTCInGameMenu.h'); r(' _CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_COPY_DECL,','')
r('counted agree_descriptive. @@MOVES@@' if 'counted agree_descriptive. @@MOVES@@' in t else '@@MOVES@@',"""@@MOVES@@ Six moves are added, because the predictor does not make them:
  - 0x0040D870 and 0x005ED940 have one name now and a line in DESCRIPTIVE.tsv; 0x0046AECC was consistent at HEAD and gets such a line.
  - 0x0122AAF0, the static initializer of `LastSearchIndex`, counts as closed when its datum 0x013D2D48 has one name. 0x0043F400 counted as open for a short name shared by three addresses. The rows and names of these two do not change.
  - 0x0043E1C0 is described above.""")
r('@@DEEP@@',"""**Deeper than the builder's three include levels:** 38,782 rows reach a changed header at any depth by my count, 37,242 within three levels (logs/hdrdeep.py). The builder's own equiv_check.py over the 1,540 others: 0 differ (logs/HDR_DEEP_ROWS.txt). Control: with a marker line in fable_containers.h the same run reports all 392 of them that open a changed header; the other 1,148 open none (logs/hdrreach.py).
""")
r('@@MTLIST@@',open('/tmp/ed6_mtl.txt').read()); r('@@VAR@@ wrong variants, each compiled and linked to its test: all @@VAR@@ fail','%d wrong variants, each compiled and linked to its test: all %d fail'%(NV,NV)); t=t.replace('@@MT@@','%d'%NM)
for a,b in (('CN',NC[0]),('CF',NC[1]),('CX',NC[2]),('CS',NC[3])): r('@@%s@@'%a,str(b))
import re
print(sorted(set(re.findall(r'@@\w+@@',t))),len(t)); open(D+'06B2.in','w').write(t)
r('and 0x0064A3ED (only the copies change).','and 0x0064A3ED (only the copies change). 0x0064A3ED and 0x00655EEA switch to speed and back, between `#ifdef _MSC_VER` lines, around `ReleaseData` and the destructor.'); open(D+'06B2.in','w').write(t)
# ---- second round: own-object tests of five more rows, open decisions on top
def cut(a,b,new):
    global t; i=t.index(a); j=t.index(b,i); t=t[:i]+new+t[j:]
cut('- **OPEN WORK, 51 rows keep','- **13 tests run',"""- **OPEN WORK, 46 rows are in MODEL_TESTS.tsv.**
  - 44 keep HEAD's test. They pass, but these tests hold their own copy of the function, so they are not evidence for the row.
  - The tests of 0x00413120 and 0x0057CDB5 include the row's source file. They are HEAD's tests with the new names in them.
  - In @@SAME@@ of the 46 rows the object is HEAD's byte for byte apart from symbol names. In the others only helper copies come, go or change, and the own function is equal: @@OTHER@@.
""")
cut('- **13 tests run','- **OPEN WORK, local models',"""- **18 tests run the row's own object.** 16 are new: 0x0043F450 0x004364C0 0x0045BCF2 0x0046AD59 0x0046AECC 0x0046C022 0x00472E83 0x00472EDA 0x00477169 0x00487CF0 0x00493617 0x00647357 0x00647403 0x0064A3ED 0x00655EEA 0x00ABCF10. In 0x004022B0 and 0x00435530 HEAD's own-object tests take the new names. The test of 0x005814C9 takes the new names too.
- **Wrong variants: 78, all 78 fail** (logs/WRONG_VARIANTS.txt). 76 were linked as objects to the test; the 2 of 0x0057CDB5 were compiled with it.
""")
cut('  - **0x00A86E20, `allocator<long>::deallocate`, please read:**','- **Names:**','''  - 0x00A86E20, `allocator<long>::deallocate`: see the decision at the top.
''')
r('**On top: open work and what needs reading**\n\n','''**On top: decision, open work and what needs reading**

- **DECISION: a new difference between two unused copies.** `std::allocator<long>::deallocate` has 18 bytes in 0x00A86E20 and 20 in landed 0x0066EAB7, the one HEAD object with this name. No address in the tables has the name. The row is compiled for speed and 0x0066EAB7 for size; with size mode the own function 0x00A86E20 has 78 bytes for 117. Nothing refers to either copy. A size-mode specialization of this one member in the row would give 20 bytes and change nothing else in the object (measured, not in the kit). Fable.exe has the 18-byte form at 667 places and the 20-byte form at 186.
- **Debt at HEAD, not changed:** 0x00435530 and landed 0x00434C90 both define `CDisplayEngine::EndScreenFadeOut` strongly (59 bytes in 0x00435530, before and after). 6b counts it as HEAD debt.
''')
r('They need 0x00431020 as a pick-any home first; that comes with 0x00675E20 in C_ONE_06C.','They need 0x00431020 as a pick-any home first; that is a later part.')
r('0x005ED940 and 18 landed objects outside the kit have the same copy','0x005ED940 (in the kit) and 0x00B9C710 and 18 more landed objects have the same copy')
r('(logs/expmoves.py), as in C_ONE_06A','(logs/expmoves.py, called with `@@ARGS@@`), as in C_ONE_06A')
_k=lambda d:sorted((v[1],v[2]) for v in d.values())
import sys; sys.path.insert(0,os.environ['S']+'/keep/ED6'); import fcmp
_n=os.environ['S']+'/lanes/ED2/n1/w/06B/'; T=[l.split('\t')[0] for l in open(os.environ['S']+'/lanes/ED2/kit_C_ONE_06B/extra/MODEL_TESTS.tsv')][1:]; assert len(T)==46
_o=[a for a in T if _k(fcmp.f(_n+'oh/obj/%s.obj'%a))!=_k(fcmp.f(_n+'on/obj/%s.obj'%a))]
r('@@SAME@@','%d'%(46-len(_o))); r('@@OTHER@@',' '.join('0x'+a.upper() for a in _o))
r('@@ARGS@@',re.search(r'expmoves\.py \$K (.*?) \|',open(os.environ['S']+'/keep/ED6/after06B.sh').read()).group(1))
r('No test on the own object of the 51 rows above.','No test on the own object of the 44 rows above.')
print(sorted(set(re.findall(r'@@\w+@@',t))),len(t)); open(D+'06B2.in','w').write(t)
# ---- third round: copies counted on the full set of landed objects (copyfull.py), 00a86e20 is no exception
import collections
r('decision, open work and what needs reading','open work and what needs reading')
cut('- **DECISION: a new difference','- **Debt at HEAD','')
_nh=[l.split('\t') for l in open(_n+'tab/COPY_NOHOME.tsv')][1:]; _nh=[q for q in _nh if '@?A0x' not in q[1]]; _c=collections.Counter('found' if q[3].startswith('found') else q[3] for q in _nh)
_f=[l.rstrip('\n').split('\t') for l in open(_n+'tab/COPY_FULL.tsv')][1:]; assert len(_f)==len(_nh)
_s=lambda q:(int(q[4])>0,int(q[5])>0); _k2=collections.Counter(_s(q) for q in _f); assert _k2[(False,True)]==0; assert all(q[3]=='no' for q in _f)
cut('- **Copies without a home:','- **Names:**','''- **Copies without a home: %d** (logs/COPY_NOHOME.tsv; my own helper functions are not counted). Same bytes found in Fable.exe: %d (no proof of the name); not found: %d; too short to search: %d. The own function calls none of them.
  - **Compared with every landed object** (logs/COPY_FULL.tsv, logs/copyfull.py: 52,441 objects; rows changed since that set was built are read from today's head). %d copies are equal in every landed object that has them. %d have a form that is landed already, and other landed objects have another form. %d stand in no other landed object. **No copy differs from every landed copy of its name.**
  - `std::allocator<long>::deallocate` in 0x00A86E20 is one of the second group: 18 bytes, as in landed 0x00440990.
  - 0x0046AECC, 0x00472EDA and 0x004ED2F1 had six copies in a new form. The place of their `#pragma optimize` lines cures that; see Controls.
'''%(len(_nh),_c['found'],_c['not found'],_c['too short'],_k2[(True,False)],_k2[(True,True)],_k2[(False,False)]))
cut('- **State at the end of the unit,**','## Shared headers','''- **State at the end of the unit,** which VC7.1 uses for the template instances: `optimize("y", on)` in 0x0046AECC 0x00472EDA 0x00647357 0x00647403. Own functions equal with and without; the unused copies then have the form of the landed objects.
- **Place of `optimize("s", on)` in 0x004ED2F1:** above the headers. The unused copy of `CShopItemDef::operator=` then has the 40 bytes of the landed copies; below the headers it has 42. The other functions are equal.

''')
print(sorted(set(re.findall(r'@@\w+@@',t))),len(t)); open(D+'06B2.in','w').write(t)

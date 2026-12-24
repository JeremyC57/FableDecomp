import os,re
D=os.environ['KITS']+'/C_SCRIPTTAB_06'; p=D+'/README.md'; t=open(p).read()
def r(a,b):
    global t; assert t.count(a)==1,a; t=t.replace(a,b)
r("- Bytes of a copy changed: `1` in 0x00E54290.\n","- 0x00E54290: the exception table of the object is shorter by one entry, because the copy of the destructor `??1CV_BeardyBaldyScript@NScript@@UAE@XZ` with its unwind code has left (its own function has the same bytes).\n")
t=re.sub(r"(- Copies that (?:left|came): )((?:`\$[LT]\d+` \(0x00E54290\); )+)",r"\1",t); assert '$L54' not in t
r("The trailing comment of a replaced line stays as a comment line of its own (1 row: 0x00E54290).","0x00E54290 gets the comment `// Flags: /O2 /Oy /W3 /EHsc`; the catalog has the same flags already. An empty line stands there where `virtual void v00();` was.")
r("| 2: 0x00D835A0 0x00EA80A0 | BETTER | `` |","| 2: 0x00D835A0 0x00EA80A0 | table gone | nothing: the scaffold that made the row emit the class table is dropped. 0x00D83400 and 0x00EA86C0 emit these two tables, all slots right (`VT_GONE.tsv`) |")
r("57 OK, 20 BETTER.","57 OK, 18 BETTER, 2 without a table now.")
r("## 4. Not checked","- RS6 group G028 (rows that need `#define FABLE_RETAIL_CLEVELSCRIPTBASE`): **37** of its 115 rows. 74 more are in C_TABSWITCH_1.\n\n## 4. Not checked"); t=t.replace("V_ESCORT 1).\n\n- RS6","V_ESCORT 1).\n- RS6")
open(p,'w').write(t)
t=open(p).read()
r("| SDLB | 34 | the same line is deleted, and","| SDLB | 34 | the declaration `virtual ~X();` of the local class is deleted (retail's class leaves its destructor to the compiler), and")
r("They come from classes in the rows that this kit does not touch; what they do differently was not run.","They come from classes in the rows that this kit does not touch; what they do differently was not run. The 18 copies of `??_GCScriptThing` stand in slot 0 of the class table of `CScriptThing` in the same object, so they are used and stay open work. The other four copies have no reference in their object (`name_risk/research/used_copies/USED_COPIES.tsv`).")
r("- Names: all 283 declared functions stand in FableWin.pdb","- 283 slots name another function than before (deleting destructors not counted), 265 virtual functions are written into the rows. The difference: 24 slots are in the base class table that comes with the shared header in 0x00D12CB0, 0x00D7C700 and 0x00DC2570 (8 each, no line in the row), and 6 lines are in 0x00D835A0 and 0x00EA80A0, which emit no class table any more.\n- Names: the functions in these 283 slots all stand in FableWin.pdb")
r("## 4. Not checked, and left out\n","## 4. Not checked, and left out\n\n- 0x00DD1F40 calls 0x00CDB3C0 as `??1CCrateTeamManager@CQ_OrchardFarmRaidScript@NScript@@QAE@XZ`, while the landed name is `??1CCrateTeamManager@@QAE@XZ`. HEAD has the same line and the binding for this row; which name is right is an open question."); t=t.replace("is an open question.\n\n- The rows keep","is an open question.\n- The rows keep")
open(p,'w').write(t)

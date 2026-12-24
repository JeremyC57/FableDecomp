import os,sys
p=os.environ['KITS']+'/C_LOCALBODIES_1/README.md' if 'KITS' in os.environ else os.environ['S']+'/codex_review/kits/C_LOCALBODIES_1/README.md'
t=open(p).read()
def r(o,n,c=1):
    global t
    assert t.count(o)==c,(t.count(o),o); t=t.replace(o,n)
r('groups LOCAL_DECL (36 rows) and VERTEXBUFFERBASE_CTOR (2 rows). 38 rows;','groups LOCAL_DECL (36 rows) and VERTEXBUFFERBASE_CTOR (2 rows), and one row that builder B\'s note on 0x00AC96E0 led to, 0x00AC8A60. 39 rows;')
r('Built at 2baf76d759,','Built at 5181238fad,')
r("the empty ~CChunkedFileSaver in 0x00AA7550.\n","""the empty ~CChunkedFileSaver in 0x00AA7550.

**0x00AC96E0 and 0x00AC8A60 (COptimisedPrimitive::UpdateContractions and UpdateCost).** UpdateContractions keeps a visible UpdateCost, because retail's call leaves registers alone as only a visible body allows. At HEAD that copy had 132 bytes against 121 in Fable.exe and was a strong symbol beside the landed row 0x00AC8A60. It is now inline, sees the bodies of insert_equal and _M_insert, and does not see erase. The three copies of 0x00AC96E0 equal Fable.exe at 0x00AC8A60, 0x00AD54B0 and 0x00AD4540. The landed row 0x00AC8A60 carried an _M_insert whose last two stores stood in the other order (`left = right = 0` stores +0xC first; retail stores +8 first at 0x00AD45EF). It is two statements now, and that copy equals 0x00AD4540 as well.
""")
r('**Copies that leave: 36.**','**Copies that leave: 37.**')
r('| 0x00ADBE50 | CVertexGroupBlock',"| 0x00AD3C30 | std::_Rb_tree<float, pair<float const, CCountedPointer<CVertexPairContraction>>>::erase | 0x00AC96E0 | 103 / 103 | not listed |\n| 0x00ADBE50 | CVertexGroupBlock")
r('**Copies that become equal to the landed row: 12**','**Copies that become equal to the landed row: 16**')
r('| 0x00AA8D30 | CChunkedFileSaver','| 0x00AC8A60 | QuadricOptimiserInternals::COptimisedPrimitive::UpdateCost | 0x00AC96E0 | 132 / 121 | not listed |\n| 0x00AD4540 | std::_Rb_tree<float, pair<float const, CCountedPointer<CVertexPairContraction>>>::_M_insert | 0x00AC8A60 0x00AC96E0+ | 216 / 216 | not listed |\n| 0x00AD54B0 | the same tree\'s insert_equal | 0x00AC96E0+ | - / 64 | not listed |\n| 0x00AA8D30 | CChunkedFileSaver')
r('41 entries closed,','41 entries closed (0x00AC8A60 is not in the plan),')
r('byte-equal in all 38 rows','byte-equal in all 39 rows')
r('For 21 of them the census','For 21 of the 36 copies of the plan the census')
r('nothing in the object used. 0x00B2BD80:',"nothing in the object used. 0x00B2BD80:")
r('Each was compared with the landed row\'s own object: same bytes, same relocations, same names behind them.','Each was compared with the landed row\'s own object: same bytes, same relocations, same names behind them. The copies of 0x00AC96E0 and 0x00AC8A60 were also compared with Fable.exe directly (relocation fields masked, call targets resolved). The erase copy that leaves 0x00AC96E0 was called by the old UpdateCost copy; retail\'s UpdateCost calls 0x00AD3C30 at 0x00AC8A7D.')
r('- Build: 38 rows proven, 38 unchanged leaves, 0 lines left. Behaviour tests of the rows: 38 PASS','- Build: 39 rows proven, 39 unchanged leaves, 0 lines left. Behaviour tests of the rows: 39 PASS')
r('subject: land: 38 callers','subject: land: 38 callers')
r('- Body: 38 rows carried','- Body: 39 rows carried')
r('The callers now declare the function,','They now declare the function,')
r('land: 38 callers use','land: 39 rows use')
open(p,'w').write(t)

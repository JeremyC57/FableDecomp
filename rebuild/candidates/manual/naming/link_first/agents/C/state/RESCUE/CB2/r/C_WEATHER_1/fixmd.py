# fixmd.py : after every rdme.sh; sentences that the generator does not have
import os
p=os.environ['S']+'/codex_review/kits/C_WEATHER_1/README.md'; t=open(p).read()
def r(a,b):
    global t
    if b in t: return
    assert t.count(a)==1,(t.count(a),a[:60]); t=t.replace(a,b)
r('So lines 10035 and 10036 of rebuild/oracles/link_order_first.tsv (0x0066E370 before 0x00B54890 and before 0x00B54E30) are','So the two lines of rebuild/oracles/link_order_first.tsv that put 0x0066E370 before 0x00B54890 and before 0x00B54E30 (10033 and 10034 at 47d946697b) are')
r('It read 571 rows.','It read 572 rows.')
r('29 rows. 0 functions take another name;','29 rows: the 19 of the title and ten that come along (0x00BE6880, 0x00BE7D70, 0x00BEAB40, 0x00BF3860, 0x00BF4570, 0x00BF6130, 0x00BF6160, 0x00BF6930, 0x00BF6D50, 0x00BF8810). The text of these ten changes by the headers only and their files are not in the kit; their objects are the same as at HEAD. 0 functions take another name;')
r('C_WEATHER_1 renamed homes 19 call sites 53 groups to look at 1\n','C_WEATHER_1 renamed homes 19 call sites 53 groups to look at 1. The one: a call of PeekLandscapeHeight at 0x00B567E4 has no caller row to pair with. It is in 0x00B566B0, which no row covers and Fable.exe never refers to (UNREFERENCED_INCOMPLETE_02.tsv).\n')
a='- No used copy in the kit\'s objects differs from its home.\n'
r(a,a+'- More than one function under one name (owner rule): each of the five names has one form in the PDBs and one address in Fable.exe. The calls of RenderRain and RenderSnow go to 0x00B52DD0, and every call of PeekLandscapeHeight in Fable.exe (eleven) goes to 0x00B439C0.\n- Step labels of this build against those of the finished build of C_FILLINSERT_1: 30 of 30, same order.\n- foreignsel.py: no strong definition of a foreign name in the objects of the 19 rows. Of the ten that come along 0x00BE6880 has one, SetTargetVertexNormal of 0x00BE66F0, as at HEAD. norefs.py: no such sentence. unwpar.sh: no row is renamed.\n')
a="- 0x0041C150 (CGraphicFrame::UnInitialise)"
r(a,"- **0x00BE6880**, one of the ten rows that come along, writes a strong copy of SetTargetVertexNormal 0x00BE66F0, as at HEAD; the bytes are equal. It is line 2284 of A's table of double definitions (DOUBLE_DEFS_2026-12-23.tsv) and not part of this kit.\n"+a)
import re
t=re.sub(r"\*\*Called names\.\*\*[^\n]*\n\n\| Target \| Name \| Rows \|\n\|---\|---\|---\|\n\n","",t); assert 'Called names' not in t
a="The three functions that call each other have to stand together:"
r(a,"CGraphicDataBank::PeekGraphicInfoFrame is marked FABLE_FORCEINLINE there: with plain `inline` RenderSnow has 1,837 bytes instead of 1,901, and nothing else in the object changes. "+a)
b="Five rows (0x00B3FC40, 0x00B41770, 0x00B41A80, 0x00B439C0, 0x00B52DD0) run the shared assembler helpers for the rounding; each has its own `// Retail-asm:` line with address and instruction. RenderRain 0x00B54890 and RenderSnow 0x00B54E30 have no such line any more and count as plain C++: their own code in Fable.exe has no `fistp`, and at HEAD the line was there only because their files held a second text of ClipBoxToLandscape. It began, in both files: `// Retail-asm: same-TU callee body only (this row's own leaf has no asm): ClipBoxToLandscape 0x00B52DD0 expands the shared helpers GFFloatToLongFloor (...), GFFloatToLongCeil (...) and GFFloatToLongNear (...)`. "
r(a,b+a)
open(p,'w').write(t); print('FIXMD ok')

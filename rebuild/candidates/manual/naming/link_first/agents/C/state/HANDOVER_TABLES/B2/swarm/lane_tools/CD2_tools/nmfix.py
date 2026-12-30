# nmfix.py: hand sentences of C_SCRIPTNAMES_1's README after readme_nm.py and small.py
import os
p=os.environ['KITS']+'/C_SCRIPTNAMES_1/README.md'; t=open(p).read()
def r(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a[:70]); t=t.replace(a,b)
r("Rows outside the list that changed: 0x00DFCA90 0x00DFE0F0 0x00E54E90","Three rows outside the list, 0x00DFCA90 0x00DFE0F0 (`CQ_TraderConflictGoodScript.h`) and 0x00E54E90 (`CV_BookCollectingScript.h`), include a changed header and are checked with the kit: their sources do not change, and every function, class table and relocation of their objects is the same before and after.")
r("  - `// Leaf:` comments, no function is renamed: 16 rows had none and get it; the full symbol in place of a short name in 26 rows.","  - `// Leaf:` comments: all 42 rows name the retail symbol now; 16 rows had no such line.")
r("| Header | Opt-in | Used by |","| Header (`rebuild/include/engine/`) | Opt-in | Used by |")
r("\n## 2. Evidence","""
**COMDAT selection.** Ten rows change from "one definition only" to "pick any": the compiler emits a deleting destructor itself and always marks it so. They are the ten `??_G` rows of the table: 0x00CE0EC0 0x00D2D900 0x00D732C0 0x00E37660 0x00E57A80 0x00E5FCB0 0x00E5FCE0 0x00E5FD10 0x00E839D0 0x00EE1BE0. The gate's own report (`home_change.py --report`) finds no other change of this kind.

0x00E37660 takes its text from `CV_ArcheryCompetitionScript.h`: its opt-in `FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_EMIT_VFTABLE` also declares the virtual `RegisterMain`, which the class table of the PDBs has and the header lacked.

## 2. Evidence""")
open(p,'w').write(t)
t=open(p).read()
r("- Most of the behaviour tests hold a model of their own of the function; they were not changed.","- Most of the behaviour tests hold a model of their own of the function; they were not changed. Two tests called the row's function by its old name and get the new one with the PDB's nested class: the tests of 0x00D732A0 and 0x00DFB100.")
open(p,'w').write(t)

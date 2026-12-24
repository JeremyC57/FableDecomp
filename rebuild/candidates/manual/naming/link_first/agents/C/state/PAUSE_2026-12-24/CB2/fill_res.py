import os
L=os.environ['L']; p=L+'/extra/C_RES_1/README.md'; t=open(p).read()
def r(a,b):
    global t
    assert t.count(a)==1,(a,t.count(a)); t=t.replace(a,b)
r("Built at BASEHASH","Built at 3937361d27")
r("The tables in the kit's objects had WRONGBEFORE wrong slots before (`vtgate2.py` on the objects of BASEHASH); WRONGNOW.","The tables in the kit's objects had 61 wrong slots before (`vtgate2.py` on the objects of 3937361d27). Three are left, all of one kind: slot 0 of CEngineLandscapePatch's table in the unit 0x00BF3A10 and its two thin rows, see 0x00BDD3E0 below.")
r("byte-equal in all 70.","byte-equal in all 68, and in the two rows that follow, 0x00A98430 and 0x00BDD640.")
r("(`logs/HOME_COPIES.txt`). OUTSIDE","(`logs/HOME_COPIES.txt`: 308 rows compiled at 605d3a0ba5, 62 copies; the build's own step 6b read them again at 3937361d27: 62 copies of 0x0041BDB0, all identical). Of the other functions that the kit names, 11 copies in outside objects are identical, and one is not:\n\n| Function | Home | Copy in | Bytes | Used | What differs | Cured by |\n|---|---|---|---|---|---|---|\n| ??_GCLandscapeBackgroundTreeNode@@UAEPAXI@Z | 0x00BF8CE0 (30 bytes) | 0x00BF6E20, the constructor of the class | 30 | yes, by the class table | the copy frees with the global operator delete; retail calls CEngineLandscapeMemoryManager::FreeVirtual | 0x00BF6E20 itself: its own class lacks the operator delete |\n\nThe copy is the same at HEAD, its home was pick-any there already, and this kit does not touch the row. It behaves differently from retail, so it is open work: 0x00BF6E20 is to take the class of the shared header with that operator delete.")
open(p,'w').write(t)

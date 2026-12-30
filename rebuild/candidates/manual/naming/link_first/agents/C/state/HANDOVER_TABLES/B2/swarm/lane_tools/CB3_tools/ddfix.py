# ddfix.py: hand sentences of C_DTORDECL_1's README
import os,re
p=os.environ['KITS']+'/C_DTORDECL_1/README.md'; t=open(p).read()
def r(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a[:70]); t=t.replace(a,b)
r("the local movie class gets its real base class `CScriptGameResourceObjectBase` and its real member `CCountedPointer<CScriptGameResourceObjectMovieBase>`; the destructor stays implicit, as in retail","the local movie class gives way to the shared `engine/CScriptGameResourceObjectMovieBase.h` and `engine/CScriptGameResourceObjectBase.h`, whose destructors are implicit, as in retail (see below)")
r("\n**Effect, measured on the objects","""
**The movie class.** At HEAD each of the five rows had its own `CScriptGameResourceObjectMovieBase` with made-up members `Destroy` or `DestroyInline`, and three of them (0x00D37530 0x00DC3FC0 0x00E1B1F0) called 0x006E7B80 as the destructor of a class `CScriptGameResourceObjectMovieFull` that exists nowhere. Now they use the shared headers and call `~CScriptGameResourceObjectMovieBase`, the landed name of 0x006E7B80. The line that bound the made-up name goes (`TABLE_CHANGES.tsv`). The row's copies of `??0`, `??1` and `??_G` of the movie class, and `~CCountedPointer` of its member, equal their landed homes.
  Two helpers are scaffolding, not retail: `DestroyMembers` is an inline function for the place where Fable.exe has the members' release expanded, and `DestroyOne` (0x00D02B80 and 0x00E7E640) is a function that nothing calls; it makes the compiler write the implicit destructor out of line, as in retail's objects.

**Effect, measured on the objects""")
r("bytes equal in every row; 0x00D37530: names; 0x00DC3FC0: names; 0x00E1B1F0: names.","bytes equal in every row. In 0x00D37530 0x00DC3FC0 0x00E1B1F0 one called name changes, `~CScriptGameResourceObjectMovieFull` to `~CScriptGameResourceObjectMovieBase` (both 0x006E7B80).")
r("6 rows, none found.","6 rows. The three copies of `~CIsThingAlive` above are the only ones, and they are named in `DIFFCOPY_REF.tsv`.")
r("The local classes left out virtual functions, so 387","The local movie class of five rows gives way to the shared header. The local classes left out virtual functions, so 387")
open(p,'w').write(t)

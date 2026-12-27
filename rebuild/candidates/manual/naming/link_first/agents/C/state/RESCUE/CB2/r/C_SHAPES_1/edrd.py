f='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SHAPES_1/rd.py'; t=open(f).read()
def rep(o,n):
    global t
    assert t.count(o)==1,(o[:60],t.count(o)); t=t.replace(o,n)
rep("'''**CTCDParticleEmitter::Create.** 0x006E11F0 is a static member; at HEAD it was a free function in a namespace made for the row.''',",
"""'''**CTCDParticleEmitter::Create.** 0x006E11F0 is a static member; at HEAD it was a free function in a namespace made for the row.''',
'''**DEFAULT_RHSET.** The variable 0x01380104 was called `g_IdentityRHSet` (0x006E13E0, 0x006DFE70) and `DefaultAxes` (0x006E11F0); both names were made up. It is `` `anonymous namespace'::DEFAULT_RHSET ``, a file static of tcd_particle_emitter.obj: Ego_r.pdb and FableWin.pdb have the variable in that object with the type CRightHandedSet, and FableWin.pdb and Ego_d.pdb have its initializer with the unnamed namespace. Fable.exe has the constant data (0,0,1, 0,1,0) there and no initializer, while FableWin has one. All 13 places in Fable.exe that hold the address of one of its six words lie in the three rows 0x006DFE70, 0x006E11F0 and 0x006E13E0. The rows only declare the variable, as 0x00762620 does with its three strings. 0x006E13E0 and 0x006DFE70 are in the kit for this name alone.''',
'''**The three strings of 0x00762620.** Their names are as at HEAD: `CLOSED_STRING_NAME` 0x013BAD8C, `LINE_STRING_NAME` 0x013BAD90 and `LEGACY_SHAPE_TYPE` 0x013BAD94. The initializers 0x0121EE30 and 0x0121EE50 build the first two from "SHAPE_TYPE_CLOSED" and "SHAPE_TYPE_LINE", 0x0121EE70 copies the third from the first; Ego_r.pdb and FableWin.pdb have the three initializers in this order.''',""")
rep("OPEN='''","""TOP='''**On top: what needs reading**

- **Three moves that the build did not foresee.** They stand in EXPECTED_MOVES.tsv by hand, as the tracker measured them. In each case the kit removes the last other spelling of the address:
  - 0x00765210 (split_unknown to agree_std): `_M_insert_overflow` of the vector of CTCShapeManager pointers. 0x00762090 called it by a name without the allocator.
  - 0x0125FEDC (standin to agree_std): the constant 0.9. 0x006E11F0 had a variable `Scale` of its own for it.
  - 0x01380104 (@@MOVE@@): the variable is DEFAULT_RHSET in all three rows that use it.
'''
OPEN='''- The test of 0x006E26F0, which is no row of this kit, has a variable of its own with the old name `g_IdentityRHSet`. It links only the object of 0x006E26F0.
""")
rep("CTCDParticleEmitter::Create (0x006E11F0) was a free function over classes of its own.'","CTCDParticleEmitter::Create (0x006E11F0) was a free function over classes of its own. The variable 0x01380104 gets its name from the PDBs in the three rows that use it.'")
open(f,'w').write(t)

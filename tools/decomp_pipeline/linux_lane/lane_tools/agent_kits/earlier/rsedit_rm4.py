import sys
N='// Naming (agent BEH58 rM4, 2026-12-07; R56-3): the constructor self respelt from the made-up `CThing*` form to the PDB {pdb}\n//   (Ego_r + FableWin); signature only (R37-2 / R51-C), the same pointer passed on. Bytes unchanged.\n'
E={
'008d81f0':[("// Leaf: ??0CModeScorpionKingTailPlunge\n","// Leaf: ??0CModeScorpionKingTailPlunge@NCreatureMode@@QAE@AAVCThing@@@Z\n"+N.format(pdb='??0CModeScorpionKingTailPlunge@NCreatureMode@@QAE@AAVCThing@@@Z')),
 ("    CModeScorpionKingTailPlunge(CThing* thing);\n","    CModeScorpionKingTailPlunge(CThing& thing);\n"),
 ("CModeScorpionKingTailPlunge::CModeScorpionKingTailPlunge(CThing* thing)\n    : CModeStandBase(*thing)\n","CModeScorpionKingTailPlunge::CModeScorpionKingTailPlunge(CThing& thing)\n    : CModeStandBase(thing)\n"),
 ("    PCreature = (CThingCreatureBase*)thing;\n","    PCreature = (CThingCreatureBase*)&thing;\n")],
'007437c0':[("// Leaf: ??0CModeDragonFlying\n","// Leaf: ??0CModeDragonFlying@NCreatureMode@@QAE@AAVCThing@@@Z\n"+N.format(pdb='??0CModeDragonFlying@NCreatureMode@@QAE@AAVCThing@@@Z')+"//   The local CModeDragonFlyingBase stand-in keeps its inline CThing* ctor (not emitted: inlined, novtable).\n"),
 ("    CModeDragonFlying(CThing* thing);\n","    CModeDragonFlying(CThing& thing);\n"),
 ("CModeDragonFlying::CModeDragonFlying(CThing* thing)\n    : CModeDragonFlyingBase(thing)\n","CModeDragonFlying::CModeDragonFlying(CThing& thing)\n    : CModeDragonFlyingBase(&thing)\n")],
'00743be0':[("// Leaf: ??0CModeIceTrollGroundSmashIcicleAssault\n","// Leaf: ??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@AAVCThing@@@Z\n"+N.format(pdb='??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@AAVCThing@@@Z')),
 ("    CModeIceTrollGroundSmashIcicleAssault(CThing* thing);\n","    CModeIceTrollGroundSmashIcicleAssault(CThing& thing);\n"),
 ("CModeIceTrollGroundSmashIcicleAssault::CModeIceTrollGroundSmashIcicleAssault(CThing* thing)\n    : CModeStandBase(*thing)\n","CModeIceTrollGroundSmashIcicleAssault::CModeIceTrollGroundSmashIcicleAssault(CThing& thing)\n    : CModeStandBase(thing)\n")],
'00743990':[("// Leaf: ??0CModeDragonStrafeBurninate\n","// Leaf: ??0CModeDragonStrafeBurninate\n// Naming (agent BEH58 rM4, 2026-12-07; R56-3 caller census): the row-local model of the base ctor 0x007437C0 now spells the PDB\n//   ??0CModeDragonFlying@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; that row's new self), passed *thing. This row's own self is unchanged. Bytes unchanged.\n"),
 ("    CModeDragonFlying(CThing* thing);      // 0x007437C0\n","    CModeDragonFlying(CThing& thing);      // 0x007437C0\n"),
 ("    : CModeDragonFlying(thing)\n","    : CModeDragonFlying(*thing)\n")],
}
for a,rep in E.items():
    p=a+'.cpp'; s=open(p).read()
    for x,y in rep:
        assert s.count(x)==1,(a,x); s=s.replace(x,y)
    open(p,'w').write(s)
print('ok')

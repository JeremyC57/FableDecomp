# hdfix.py DIR: comment heads that still speak of the local copies which the kit replaced
import sys,glob
SUB=[('; no engine header exists for this class, so `this` is modelled locally.','; the class is in its shared header.'),
('and `this` is modelled locally; member names','in the shared class; member names'),
('// bytes, so `this` is modelled locally with PShot at +0x114.','// bytes, with PShot at +0x114.'),
('flattens the base; modelled locally (CCombatActionBase','flattens the base unless the row asks for the constructors (CCombatActionBase'),
('// but it flattens the bases and models the vptr as data, so a constructor calling the base constructor cannot use it:\n// local model of the base (retail CCreatureAction_BlockBase is 0x124 bytes). Header debt (NOTES.md).\n','// and with its constructors switch it derives from CCreatureAction_BlockBase (0x124 bytes in retail).\n'),
('// Callees: 0x00855AF0 ??0CCreatureAction_BlockBase@@QAE@AAVCThingCreatureBase@@0JJ@Z (Ego_r.pdb spelling: references;\n// reloc_bindings carries the pointer stand-in ??0CCreatureAction_BlockBase@@QAE@PAVCThingCreatureBase@@0JJ@Z from landed\n// 0x00855AF0).\n','// Callees: 0x00855AF0 ??0CCreatureAction_BlockBase@@QAE@AAVCThingCreatureBase@@0JJ@Z (Ego_r.pdb).\n'),
('so the header\n// disagrees with the bytes and a local model with the retail offsets is used.\n','which\n// the shared header follows under its constructors switch.\n')]
n=0
for f in glob.glob(sys.argv[1]+'/e/*.cpp'):
    t=o=open(f).read()
    for a,b in SUB: t=t.replace(a,b)
    if t!=o: open(f,'w').write(t); n+=1
print('heads',n)

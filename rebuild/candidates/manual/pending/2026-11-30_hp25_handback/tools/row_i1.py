#!/usr/bin/env python3
"""row_i1.py <out>: HP21 item 1: 0x00724010 defines FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE beside its opt-ins, drops the local
`float GetAirResistance();` and calls the base member (?GetAirResistance@CTCPhysicsBase@@QBEMXZ)."""
import sys, io
src = '/home/user/FableDecomp/rebuild/src/compiled/00/72/CTCPhysicsStandard_OnCreate_00724010.cpp'
t = io.open(src, encoding='utf-8', newline='').read(); nl = '\r\n' if '\r\n' in t else '\n'
a = '#define FABLE_RETAIL_CTCPHYSICSBASE_HP16_DECLS  // HP16: GetWorldMap / CreatePPhysicsMeshInfo on this view' + nl
b = '#define FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE  // HP21: GetAirResistance on this view' + nl
c = '//   and the physics def (+0x38) are the view\'s flat Position_X / PhysicsDef_Object words, read in place.' + nl
cm = nl.join(['// HP21 (2026-11-30, F513-1 / R513-2): GetAirResistance 0x006AFDE0 is the header\'s CTCPhysicsBase member (Ego_r.pdb / FableWin.pdb',
              '//   ?GetAirResistance@CTCPhysicsBase@@QBEMXZ, public const) from the new FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE opt-in; the local',
              '//   CTCPhysicsStandard declaration (a stand-in spelling) is gone.', ''])
d = '    float GetAirResistance();                       // 0x006AFDE0' + nl
for x in (a, c, d): assert t.count(x) == 1, x
t = t.replace(c, c + cm).replace(a, a + b).replace(d, '')
io.open(sys.argv[1], 'w', encoding='utf-8', newline='').write(t); print('WROTE', sys.argv[1])

#!/usr/bin/env python3
"""edit_i1.py <inc_new>: HP21 item 1 add-only opt-in FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE in engine/CTCPhysicsBase.h,
GETMASS's form on both branches (after each GETMASS block)."""
import sys, io
p = sys.argv[1] + '/engine/CTCPhysicsBase.h'
t = io.open(p, encoding='utf-8', newline='').read()
nl = '\r\n' if '\r\n' in t else '\n'
R_ANCH = '#endif // FABLE_RETAIL_CTCPHYSICSBASE_GETMASS' + nl
R_ADD = nl.join([
 '#ifdef FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE',
 '// HP21 opt-in (2026-11-30, row 0x00724010 CTCPhysicsStandard::OnCreate; F513-1, RHP15-6: a new opt-in): Ego_r.pdb / FableWin.pdb',
 '// ?GetAirResistance@CTCPhysicsBase@@QBEMXZ (public const, out of line in retail at 0x006AFDE0). Declaration only: no layout change.',
 'public:',
 '    float GetAirResistance() const;                                    // 0x006AFDE0',
 '#endif // FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE', ''])
F_ANCH = nl.join([
 '    float GetMass() const;                                   // 0x006AFE00',
 '#endif', ''])
F_ADD = nl.join([
 '#ifdef FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE',
 '    // HP21 opt-in (2026-11-30, row 0x00724010 CTCPhysicsStandard::OnCreate): the same declaration as the retail branch\'s opt-in',
 '    // (Ego_r.pdb / FableWin.pdb ?GetAirResistance@CTCPhysicsBase@@QBEMXZ, 0x006AFDE0), for rows on this layout view. Declaration only: no layout change.',
 '    float GetAirResistance() const;                          // 0x006AFDE0',
 '#endif', ''])
assert t.count(R_ANCH) == 1 and t.count(F_ANCH) == 1
t = t.replace(R_ANCH, R_ANCH + R_ADD).replace(F_ANCH, F_ANCH + F_ADD)
io.open(p, 'w', encoding='utf-8', newline='').write(t); print('EDITED', p)

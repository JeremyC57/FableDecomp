#!/usr/bin/env python3
"""shader_blocks.py: add-only switch FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE for CPixelShader.h / CVertexShader.h: retail's slot 1 of 0x0129A054 and 0x0129B3D0 is CShaderBase::GetDebugName 0x00987CF0
(Ego_r has no override, only the debug PDB FableWin); run after blocks.py and sound_blocks.py."""
import os, subprocess
W = os.environ['FABLE_ROOT']; B = os.environ['S'] + '/research/C5/blocks'; M = 'FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE'
for c in ('CPixelShader', 'CVertexShader'):
    h = 'engine/%s.h' % c; t = open(W + '/rebuild/include/' + h, newline='').read(); nl = '\r\n' if '\r\n' in t else '\n'; L = t.split(nl); i = [k for k, l in enumerate(L) if 'virtual CCharString GetDebugName() const;' in l]; assert len(i) == 1
    L[i[0]:i[0] + 1] = ['#ifndef %s   // retail\'s slot 1 is CShaderBase\'s 0x00987CF0; the override exists in the debug PDB only' % M, L[i[0]], '#endif']
    open(B + '/' + h, 'w', newline='').write(nl.join(L)); r = subprocess.run(['diff', '-u', '--label', 'a/rebuild/include/' + h, '--label', 'b/rebuild/include/' + h, W + '/rebuild/include/' + h, B + '/' + h], capture_output=True, text=True).stdout; open(B + '/%s.diff' % c, 'w').write(r)
    m = open(B + '/MACROS.tsv').read()
    if c + '\t' not in m: open(B + '/MACROS.tsv', 'a').write('%s\t%s\t%s\n' % (c, h, M))

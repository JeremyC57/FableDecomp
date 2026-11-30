#!/usr/bin/env python3
"""mkspec_hp3.py <spec.json>: tracker spec (trk_sandbox.py) for the HP3 units: every changed landed row, relocation pairs from its HEAD
object (non-strict head grade) and its NEW object (final frozen-tree grade; the non-strict one where strict stops at HEADER_POLICY), plus
the catalog relabels. The unit source is the payload's source_cpp (work/spec_src). Repo root, python3 -I -B, lane env sourced."""
import sys, os, json, glob, contextlib, io
W = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF519'
sys.path.insert(0, W + '/tools'); import pk_all as K
V, R = K.V, K.R
HEAD = {}
for a in '0047cfc2  0047cfd3  0054a510  00437470  00437490  0054a4f0  00621720  00621c80'.split(): HEAD[a] = ('pay1', 'g1/head0')
for a in '009d5410  009d5bf0'.split(): HEAD[a] = ('pay2', 'g2/head0')
HEAD['009897c0'] = ('pay3', 'g3/head0')
for a in '0079dcb0  004fca50  004fdbc0  004fe030  00507c30  00bf6530  00bf65b0  00bf8030  00bf8810'.split(): HEAD[a] = ('pay4', 'g4/head0')
RELABEL = [['0047cfc2', 'CUserProfileManager::GetSoundVolume'], ['0047cfd3', 'CUserProfileManager::GetDialogueVolume'],
           ['00437470', 'CUserProfileManager::GetGamma'], ['00437490', 'CUserProfileManager::GetHUDAlpha'],
           ['0054a4f0', 'CUserProfileManager::GetMusicVolume'], ['0079dcb0', 'CTCPhysicalShieldSpell::IsShieldActive']]
os.makedirs(W + '/work/spec_src', exist_ok=True)
def pairs(obj, leaf, a, n):
    with contextlib.redirect_stderr(io.StringIO()):
        built, sec, gsym = V.obj_text(obj, leaf)
    hard, warn, pr = R.check(K.ROOT, V.OBJDUMP, obj, gsym, a, K.rd(int(a, 16), n), built=built)
    return gsym, sorted({(s, '%08x' % t) for _, _, s, t in pr})
spec = dict(rows=[], units=[], descriptive=[], relabel=RELABEL)
for a, (hp, hg) in HEAD.items():
    res = {}
    for k, pd, gds in (('head', f'{hp}/head', [hg]), ('new', 'payF/new', ['gF/new_strict', 'gF/new0'])):
        e = json.load(open(f'{W}/work/{pd}/{a}/payload.json'))['result']['authored'][0]
        n = int(open(f'{W}/work/{pd}/{a}/oracle.tsv').read().splitlines()[1].split('\t')[2])
        obj = next(o for g in gds for o in glob.glob(f'{W}/work/{g}/{a}/wd/*/*/{a}/{a}.obj'))
        res[k] = pairs(obj, e['leaf'], a, n)
        if k == 'new':
            s = f'{W}/work/spec_src/{a}.cpp'; open(s, 'w', encoding='utf-8').write(e['source_cpp'])
    spec['units'].append(dict(addr=a, src=s, head_symbol=res['head'][0], new_symbol=res['new'][0],
                              relpairs_old=res['head'][1], relpairs_new=res['new'][1]))
json.dump(spec, open(sys.argv[1], 'w'), indent=1)
for u in spec['units']:
    print(u['addr'], 'self_same' if u['head_symbol'] == u['new_symbol'] else 'self_changed', 'pairs_same' if u['relpairs_old'] == u['relpairs_new'] else 'pairs_changed',
          sorted(set(map(tuple, u['relpairs_new'])) ^ set(map(tuple, u['relpairs_old']))))

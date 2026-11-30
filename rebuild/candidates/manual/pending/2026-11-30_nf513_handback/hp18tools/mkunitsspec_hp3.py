#!/usr/bin/env python3
"""mkunitsspec_hp3.py: work/units_spec.json for mkunits_hp3.py: per unit and row, the old / new graded symbol (objcmp evidence) and the
final frozen-tree grade status (strict, or non-strict where strict stops at HEADER_POLICY: the row's local models are unchanged debt)."""
import json, re
W = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF513'
units = {'profile_volume': ['0047cfc2', '0047cfd3', '0054a510', '0054a4f0', '00621720', '00621c80'], 'profile_gamma': ['00437470', '00437490'],
         'freebuffer': ['009d5410', '009d5bf0'], 'fogcolour': ['009897c0'], 'shieldactive': ['0079dcb0'],
         'worldmap_protected': ['004fca50', '004fdbc0', '004fe030', '00507c30'], 'bgtree_private': ['00bf6530', '00bf65b0', '00bf8030', '00bf8810']}
reason = {'profile_volume': 'HP3 item 1: selves onto the shared CUserProfileManager headers, pick-any (nf88); 0x00621720 / 0x00621C80 local accessors respelled to the PDB names (ruling Q1)',
          'profile_gamma': 'HP3 item 1: GetGamma / GetHUDAlpha onto engine/CUserProfileManager.h GAMMA, pick-any (nf88)',
          'freebuffer': 'HP3 item 2: FreeBuffer body moved into CBankFileAsyncData.h (FREEBUFFER_BODY); 0x009D5410 private pick-any (HP1 access device)',
          'fogcolour': 'HP3 item 3: UpdateFogColour defined on engine/CShaderRenderManager.h (stand-in view class retired)',
          'shieldactive': 'HP3 item 3: IsShieldActive declared in CTCPhysicalShieldSpell.h retail branch (add-only opt-in), defined on the header class',
          'worldmap_protected': 'HP3 item 3 (R491-1): CWorldMap.h LOADFROMFILE_PROTECTED; selves protected (IAE), binder 0x00507C30 defines the opt-in',
          'bgtree_private': 'HP3 item 3 (R491-1): background tree LOADTASKS_PRIVATE (AAE, long LOD); selves and binder 0x00BF8030 private, 0x00BF8810 defines the opt-in'}
ev = lambda u: 'item1' if u.startswith('profile') else 'item2' if u == 'freebuffer' else 'item3'
spec = {}
for u, rs in units.items():
    spec[u] = {'rows': {}}
    for a in rs:
        o = open(f'{W}/evidence/{ev(u)}/objcmp/objcmp_{a}.txt').readline().split()
        old, new = (o[2], o[2]) if o[1] == 'True' else (o[2], o[4])
        st = re.search(r'^\s*%s\s+(MATCH|RELOCATION_MATCH|HEADER_POLICY|DIFFER\S*)' % a, open(f'{W}/work/gF/new_strict/{a}/vland.log').read(), re.M).group(1)
        if st == 'HEADER_POLICY':
            st = re.search(r'^\s*%s\s+(MATCH|RELOCATION_MATCH|DIFFER\S*)' % a, open(f'{W}/work/gF/new0/{a}/vland.log').read(), re.M).group(1)
        spec[u]['rows'][a] = {'old': old, 'new': new, 'status': st, 'reason': reason[u]}
json.dump(spec, open(W + '/work/units_spec.json', 'w'), indent=1)
for u in spec:
    for a, r in spec[u]['rows'].items(): print(u, a, r['status'], 'same' if r['old'] == r['new'] else r['old'] + ' -> ' + r['new'])

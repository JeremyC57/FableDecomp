#!/usr/bin/env python3
"""edit_rd.py ROOT: P5C_RD_1 source edits (PLAN5 ruling 2). The shared .rdata floats 0x0128F608 (2*pi), 0x0122DEDC (0.0f) and
0x01238E00 (1/360) are compiler literals (__real@40c90fdb / __real@00000000 / __real@3b360b61): every binder writes the literal."""
import re, sys, os
R = sys.argv[1]
TWO_PI = '6.28318531f'; ZERO = '0.0f'; INV360 = '(1.0f / 360.0f)'
FILES = {
 'rebuild/src/compiled/00/4d/CObstacleNavigatorExternalInterface_GetProximityForDirectApproach_004df485.cpp': 'zero_g',
 'rebuild/src/compiled/00/4d/CObstacleNavigatorExternalInterface_GetMinPathCost_004df492.cpp': 'zero_g',
 'rebuild/src/compiled/00/4d/CObstacleNavigatorExternalInterface_GetMaxPathCost_004df499.cpp': 'zero_g',
 'rebuild/src/compiled/00/89/CGameScriptInterface_floatEntityGetHearingRadius_0089d340.cpp': 'zero_z',
 'rebuild/src/compiled/00/87/NCameraModesCProjectileWeapon_GetLookDirectionXYFromParams_00878b60.cpp': 'inv',
 'rebuild/src/compiled/00/87/NCameraModesCProjectileWeapon_SetUpParams_00878ce0.cpp': 'inv',
 'rebuild/src/compiled/00/b3/CEngineCamera_Process_00b314e0.cpp': 'cam',
 'rebuild/src/compiled/00/b4/CEnginePrimitiveRenderer2D_CEnginePrimitiveRenderer2D_00b4ac10.cpp': 'cam',
 'rebuild/src/compiled/00/c0/global_WrapAngle_00c0b4c0.cpp': 'twopi',
 'rebuild/src/compiled/00/c0/CRampedParam_SetImmediate_00c0b510.cpp': 'twopi',
 'rebuild/src/compiled/00/c2/CFader_FadeOut_00c25ea0.cpp': 'twopi',
 'rebuild/src/compiled/00/c2/CFader_GetOutput_00c25f00.cpp': 'twopi',
 'rebuild/src/compiled/00/c3/CRampedParamOwner00c38510_GetValue_00c38510.cpp': 'twopi',
 'rebuild/src/compiled/00/c3/CRampedParam00c3a8f0_IsSettledAtZero_00c3a8f0.cpp': 'twopi',
 'rebuild/src/compiled/00/c2/CInstanceManager_FindQuietestInstance_00c2d520.cpp': 'member',
 'rebuild/include/libpk/CFader.h': 'twopi',
}
NOTE = '// P5C_RD_1 (PLAN5 ruling 2): 0x0128F608 / 0x0122DEDC / 0x01238E00 are the compiler literals __real@40c90fdb / __real@00000000 / __real@3b360b61.\n'
def drop(s, pat):
    n = len(re.findall(pat, s, re.M)); return re.sub(pat, '', s, flags=re.M), n
for rel, kind in FILES.items():
    p = os.path.join(R, rel); s = open(p, encoding='utf-8', newline='').read(); o = s
    if kind == 'zero_g':
        s, n = drop(s, r'^extern float g_CombatMinDistance;[^\n]*\n'); assert n == 1, rel
        s = re.sub(r'\bg_CombatMinDistance\b', ZERO, s)
    elif kind == 'zero_z':
        s, n = drop(s, r'^extern const float g_zero_0122dedc;[^\n]*\n'); assert n == 1, rel
        s = re.sub(r'\bg_zero_0122dedc\b', ZERO, s)
    elif kind == 'inv':
        s, n = drop(s, r'^static const float (ONE_OVER_360|s_oneOver360) = 1\.0f / 360\.0f;[^\n]*\n'); assert n == 1, rel
        s = re.sub(r'\b(ONE_OVER_360|s_oneOver360)\b', INV360, s)
    elif kind == 'cam':
        s, n1 = drop(s, r'^extern const float g_TwoPi;[^\n]*\n'); assert n1 == 1, rel
        s, n2 = drop(s, r'^extern const float g_TurnsPerDegree;[^\n]*\n')
        code = s.split('\n'); out = []
        for l in code:
            if not l.lstrip().startswith('//'):
                l = re.sub(r'\bg_TwoPi\b', TWO_PI, l); l = re.sub(r'\bg_TurnsPerDegree\b', INV360, l)
            out.append(l)
        s = '\n'.join(out)
    elif kind == 'twopi':
        s, n = drop(s, r'^static const float kTwoPi = 6\.28318531f;[^\n]*\n'); assert n == 1, rel
        code = s.split('\n'); s = '\n'.join(l if l.lstrip().startswith('//') else re.sub(r'\bkTwoPi\b', TWO_PI, l) for l in code)
    elif kind == 'member':
        s, n1 = drop(s, r'^    static const float kTwoPi;[^\n]*\n'); s, n2 = drop(s, r'^const float CRampedParam::kTwoPi = 6\.28318531f;\n')
        assert n1 == 1 and n2 == 1, rel
        code = s.split('\n'); s = '\n'.join(l if l.lstrip().startswith('//') else re.sub(r'\bkTwoPi\b', TWO_PI, l) for l in code)
    assert s != o, rel
    left = [l for l in s.split('\n') if not l.lstrip().startswith('//') and re.search(r'\b(kTwoPi|g_TwoPi|g_TurnsPerDegree|g_CombatMinDistance|g_zero_0122dedc|ONE_OVER_360|s_oneOver360)\b', l)]
    assert not left, (rel, left)
    # one note line after the first comment block
    if rel.endswith('.h'):
        k = 'static const float kPi = 3.14159265f;           // 0x0128F604\n'; assert k in s
        s = s.replace(k, k + '// 2*pi 0x0128F608 is the compiler literal __real@40c90fdb, written as 6.28318531f (P5C_RD_1, PLAN5 ruling 2)\n', 1)
    else:
        i = s.find('\n', s.find('// Leaf:')) + 1 if '// Leaf:' in s else 0
        s = s[:i] + NOTE + s[i:]
    open(p, 'w', encoding='utf-8', newline='').write(s); print('edited', rel)

import sys,re
src,out,var=sys.argv[1:4]
t=open(src).read()
H={
'v1':'inline float TurnsToDegrees(float t) { return t * 360.0f; }\ninline float DegreesToRadians(float d) { return d * (1.0f / 360.0f) * 6.2831855f; }\n',
'v2':'inline float TurnsToDegrees(float t) { return t * 360.0f; }\ninline float DegreesToRadians(float d) { return d / 360.0f * 6.2831855f; }\n',
'v3':'static const float kTwoPiP = 6.2831855f;\ninline float TurnsToDegrees(float t) { return t * 360.0f; }\ninline float DegreesToRadians(float d) { return d * (1.0f / 360.0f) * kTwoPiP; }\n',
'v4':'inline float TurnsToDegrees(float t) { return t * 360.0f; }\ninline float DegreesToTurns(float d) { return d * (1.0f / 360.0f); }\ninline float TurnsToRadians(float t) { return t * 6.2831855f; }\n',
}
call={'v4':'TurnsToRadians(DegreesToTurns(TurnsToDegrees(%s)))'}.get(var,'DegreesToRadians(TurnsToDegrees(%s))')
for g in ('GetHorizontalFOV','GetVerticalFOV'):
    old='GameCamera->%s() * g_TwoPi * g_TurnsPerDegree * g_DegreesPerTurn'%g
    assert old in t; t=t.replace(old, call%('GameCamera->%s()'%g))
t=t.replace('FABLE_FORCEINLINE void CrossProduct', H[var]+'FABLE_FORCEINLINE void CrossProduct',1)
open(out,'w').write(t)

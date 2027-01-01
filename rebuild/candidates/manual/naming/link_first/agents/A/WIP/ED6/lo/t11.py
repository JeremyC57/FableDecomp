"""t10.py : w/mm: 00829d20 + 0082be60 one unit with the two file statics; w/cam1..5: 00b314e0 forms"""
import os,re
s_=open(os.environ['S']+'/keep/ED6/lo/t2.py').read(); s_=s_[:s_.index("put('00406880'")]; exec(s_.replace('w/lt2/','w/mm/'))
E=re.compile(r'extern const float g_(DegreesPerTurn|TurnsPerDegree|TwoPi);.*\n'); X=re.compile(r'(GameCamera->Get\w+FOV\(\)) \* g_TwoPi \* g_TurnsPerDegree \* g_DegreesPerTurn')
V={'cam5':('inline float DegreesToTurns(const float& d) { return d * (1.0f / 360.0f); }\ninline float TurnsToRadians(const float& t) { return t * 6.28318531f; }\ninline float TurnsToDegrees(const float& t) { return t * 360.0f; }\n',r'TurnsToRadians(DegreesToTurns(TurnsToDegrees(\1)))'),
 'cam6':('inline float TurnsToDegrees(const float& t) { return t * 360.0f; }\ninline float DegreesToRadians(const float& d) { const float& turns = d * (1.0f / 360.0f); return turns * 6.28318531f; }\n',r'DegreesToRadians(TurnsToDegrees(\1))'),
 'cam7':('inline float DegreesToTurns(const float d) { return d / 360.0f; }\ninline float TurnsToRadians(const float& t) { return t * 6.28318531f; }\ninline float TurnsToDegrees(const float& t) { return t * 360.0f; }\n',r'TurnsToRadians(DegreesToTurns(TurnsToDegrees(\1)))')}
for v,(d,r) in V.items():
    D='w/%s/'%v; R=[]; t=E.sub('',rt('00b314e0')); i=t.index('class C2DBoxF'); t=t[:i]+d+t[i:]
    if r: t,n=X.subn(r,t); assert n==2
    put('00b314e0',t); open(D+'rows','w').write('00b314e0\n')

"""t10.py : w/mm: 00829d20 + 0082be60 one unit with the two file statics; w/cam1..5: 00b314e0 forms"""
import os,re
s_=open(os.environ['S']+'/keep/ED6/lo/t2.py').read(); s_=s_[:s_.index("put('00406880'")]; exec(s_.replace('w/lt2/','w/mm/'))
t=rt('0082be60'); m='protected: void DrawMap('; assert t.count(m)==1
t=t.replace(m,'    bool IsThingAsPosBeingDrawn(const C3DVector& pos) const;\n'+m)
f=rt('00829d20'); b=f[f.index('bool CMiniMapDisplay::IsThingAsPosBeingDrawn'):].rstrip('\n')+'\n\n'
for x,y in(('m_clipAboveZ','MiniMapIsPrisonCourtyard1'),('m_clipBelowZ','MiniMapIsPrisonCourtyard2'),('m_clipBelowY','MiniMapIsHeadsmansHillNorth'),('m_clipAboveY','MiniMapIsHeadsmansHillSouth'),('g_miniMapEdgeZ','PRISON_MINIMAP_CHANGE_Z'),('g_miniMapEdgeY','HEADSMANS_HILL_MINIMAP_CHANGE_Y')): assert x in b,x; b=b.replace(x,y)
i=t.index('void CMiniMapDisplay::DrawMap('); h,g=t[:i],t[i:]
g=g.replace('51.0f','PRISON_MINIMAP_CHANGE_Z').replace('4740.0f','HEADSMANS_HILL_MINIMAP_CHANGE_Y')
t=h+'static const float PRISON_MINIMAP_CHANGE_Z = 51.0f;              // 0x01272580\nstatic const float HEADSMANS_HILL_MINIMAP_CHANGE_Y = 4740.0f;    // 0x01272584\n\n'+b+g
put('0082be60',t); put('00829d20',t); open(D+'rows','w').write('0082be60\n00829d20\n')
E=re.compile(r'extern const float g_(DegreesPerTurn|TurnsPerDegree|TwoPi);.*\n'); X=re.compile(r'(GameCamera->Get\w+FOV\(\)) \* g_TwoPi \* g_TurnsPerDegree \* g_DegreesPerTurn')
V={'cam1':('static const float g_DegreesPerTurn = 360.0f;\nstatic const float g_TurnsPerDegree = 1.0f / 360.0f;\nstatic const float g_TwoPi = 6.28318531f;\n',None),
 'cam2':('const float PI = 3.14159265f;\ninline float TurnsToDegrees(const float& t) { return t * 360.0f; }\ninline float DegreesToRadians(const float& d) { return d * (1.0f / 360.0f) * (2.0f * PI); }\n',r'DegreesToRadians(TurnsToDegrees(\1))'),
 'cam3':('inline float DegreesToTurns(float d) { return d * (1.0f / 360.0f); }\ninline float TurnsToRadians(float t) { return t * 6.28318531f; }\ninline float TurnsToDegrees(float t) { return t * 360.0f; }\n',r'TurnsToRadians(DegreesToTurns(TurnsToDegrees(\1)))'),
 'cam4':('static const float DEGREES_PER_TURN = 360.0f;\nstatic const float TURNS_PER_DEGREE = 1.0f / 360.0f;\nstatic const float TWO_PI = 6.28318531f;\ninline float TurnsToDegrees(float t) { return t * DEGREES_PER_TURN; }\ninline float DegreesToRadians(float d) { return d * TURNS_PER_DEGREE * TWO_PI; }\n',r'DegreesToRadians(TurnsToDegrees(\1))')}
for v,(d,r) in V.items():
    D='w/%s/'%v; R=[]; t=E.sub('',rt('00b314e0')); i=t.index('class C2DBoxF'); t=t[:i]+d+t[i:]
    if r: t,n=X.subn(r,t); assert n==2
    put('00b314e0',t); open(D+'rows','w').write('00b314e0\n')

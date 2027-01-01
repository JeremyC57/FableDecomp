"""c2.py DIR [n] : 0092ae70 and 0092afe0 into the unit 0092a8a0 (static LookFov)"""
import os,sys,glob
S=os.environ['S']; R=S+'/lanes/ED2/snap/'; D=sys.argv[1].rstrip('/')+'/'
def w(p,t): os.makedirs(os.path.dirname(D+p),exist_ok=True); open(D+p,'w').write(t)
rp=lambda a:glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(R):]
u=rp('0092a8a0'); U=open(R+u).read(); q=rp('0092ae70'); Q=open(R+q).read(); i=Q.index('#define'); H=Q[:i]
def one(t,a,b): assert t.count(a)==1,a; return t.replace(a,b)
U=one(U,'// Unit: GoToLibrary 0x0092ACE0 reads the same file static LookFov and stands below; its row includes this one.','// Unit: GoToLibrary 0x0092ACE0, LookAtLeaderBoard 0x0092AE70 and LookAtMap 0x0092AFE0 read the same file static LookFov and stand below; their rows include this one.')
U=one(U,'#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_GOTOLIBRARY\n','#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_GOTOLIBRARY\n#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY\n#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_LOOKATLEADERBOARD\n#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_LOOKATMAP\n')
U=one(U,'#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR\n','')   # with the third function the compiler expands the constructor in PracticeSkills and calls 0x0056C860 in LookAtLeaderBoard by itself
b=Q[Q.index('bool CAIStateGroup_ApprenticeHero::LookAt'):]
g=Q[Q.index('extern bool g_LeaderboardInUse'):Q.index('bool CAIStateGroup_ApprenticeHero::LookAt')]
U=U.rstrip('\n')+'\n\n'+g.rstrip('\n')+'\n\n// 0x0092AE70\n'+b
m=rp('0092afe0'); M=open(R+m).read(); U=U.rstrip('\n')+'\n\n// 0x0092AFE0\n'+M[M.index('bool CAIStateGroup_ApprenticeHero::LookAtMap'):]
c=rp('0092ace0'); w(c,open(R+c).read()); w(u,U); w(q,H+'#include "../src/compiled/%s"\n'%u.split('compiled/')[1]); w(m,M[:M.index('#define')]+'#include "../src/compiled/%s"\n'%u.split('compiled/')[1]); open(D+'rows','w').write('0092a8a0\n0092ace0\n0092ae70\n0092afe0\n')

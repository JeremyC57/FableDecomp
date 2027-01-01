"""c1.py DIR : group C: player_manager.cpp unit: 004498c0 (home, strong) with DestroyPlayers 0x0044A070; 0044a070 thin; shared classes"""
import os,sys,glob
S=os.environ['S']; R=S+'/lanes/ED2/snap/'; D=sys.argv[1].rstrip('/')+'/'
def w(p,t): os.makedirs(os.path.dirname(D+p),exist_ok=True); open(D+p,'w').write(t)
p='rebuild/include/engine/CPlayerManager.h'; t=open(R+p).read(); a='''private:
    CMainGameComponent*     Component;                       // +0x04
'''; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CPLAYERMANAGER_DESTROYPLAYERS
private:
    // Per-TU opt-in (row 0x0044A070): Ego_r.pdb / FableWin.pdb ?DestroyPlayers@CPlayerManager@@AAEXXZ. Declaration only.
    void DestroyPlayers();                                           // 0x0044A070
#endif
'''+a); w(p,t)
p='rebuild/include/engine/CPlayer.h'; t=open(R+p).read(); a='#ifdef FABLE_RETAIL_PLAYER_INITIALISEIFUNINITIALISED\n'; assert t.count(a)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_CPLAYER_UNINITIALISE
    // Per-TU opt-in (row 0x0044A070 CPlayerManager::DestroyPlayers): ?Uninitialise@CPlayer@@QAEXXZ, the landed row 0x00487AF0. Declaration only.
    void Uninitialise();                                         // 0x00487AF0
#endif
'''+a); w(p,t)
rp=lambda a:glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(R):]
p=rp('004498c0'); t=open(R+p).read(); i=t.index('#include'); c=t[:i]
w(p,c+'''#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYER_LIFETIME
#define FABLE_RETAIL_PLAYER_CREATECHARACTER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_PLAYER_MODES_LIST
#define FABLE_RETAIL_CCAMERA
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR             // the default constructor of CCamera
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CPLAYER_UNINITIALISE
#include "stlport/fable_containers.h"
#include "engine/CPlayer.h"
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER_TYPED_PLAYERS_PASS33
#define FABLE_RETAIL_CPLAYERMANAGER_DESTROYPLAYERS
#include "engine/CPlayerManager.h"
extern long g_NoPlayerNumber_013760b0;                   // 0x013760B0

CPlayer& CPlayerManager::GetPlayer(long number)
{
    const long count = Players.size();
    for (long i = 0; i < count; ++i)
    {
        if (Players[i]->Number == number)
            return *Players[i];
    }
    return *Players[PlayerNeutral];
}

// 0x0044A070; its row includes this one.
void CPlayerManager::DestroyPlayers()
{
    for (unsigned int i = 0; i < Players.size(); ++i)
        GetPlayer(i).Uninitialise();
    for (unsigned int j = 0; j < Players.size(); ++j)
        delete Players[j];
    Players.clear();
    PlayerNeutral = g_NoPlayerNumber_013760b0;
    MainPlayer = g_NoPlayerNumber_013760b0;
}
''')
q=rp('0044a070'); t=open(R+q).read(); w(q,t[:t.index('#include')]+'#include "../src/compiled/%s"\n'%p.split('compiled/')[1]); open(D+'rows','w').write('004498c0\n0044a070\n')

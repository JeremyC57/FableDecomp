import os,glob,re
W=os.environ['S']+'/lanes/ED2/snap/'; D='#define FABLE_RETAIL_CMAINGAMECOMPONENT\n'; HE=D+'#include "engine/CMainGameComponent.h"\n'; HG=D+'#include "fable_game.h"\n'
ACC='CMainGameComponent::GetConstantFPS()'
def V(a):
    t=open(glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1',newline='').read().replace('\r\n','\n'); r={'head':t}
    ln=re.search(r'^extern long g_[fF]ramesPerSecond;.*\n',t,re.M)[0]; g=re.search(r'g_[fF]ramesPerSecond',ln)[0]
    first=re.search(r'^(?!//)\S',t,re.M).start()
    for hn,H in (('eng',HE),):
        for pos in ('at','top'):
            for en,ex in (('acc',ACC),('float','(float)'+ACC)):
                b=t.replace(ln,H if pos=='at' else ''); 
                if pos=='top': b=b[:first]+H+b[first:]
                i=b.index(H)+len(H); c=b[i:]
                c=c.replace('(float)'+g,ex if en=='float' else ACC) if en=='float' else c
                c=c.replace(g,ex); r['%s_%s_%s'%(hn,pos,en)]=b[:i]+c
    return r

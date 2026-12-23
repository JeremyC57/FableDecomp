"""classdel.py: ??_G homes whose emitting unit lacks the class's own operator delete: adds the one declaration to the class in the unit's text and tries the thin row again. -> tmp/classdel.json"""
import sys,shutil; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
import thin_sdd as TH, respell as RS
from thin_sdd import *
OWN={'00beb550':'CEngineSubPrimitiveBase','00af8650':'CParticle','00af8620':'CRandomAcceleration'}
if __name__=='__main__':
    H=homes(); O=json.load(open(T+'/tmp/thin.json')); R2={}; B=bound(); os.makedirs(T+'/tmp/classdel',exist_ok=True); shutil.copytree(T+'/final/src/engine',T+'/tmp/classdel/engine',dirs_exist_ok=True)
    for h,v in O.items():
        if v[0] or 'differs at +e' not in v[1]: continue
        dl=[('%08x'%t) for t in X.calls(int(h,16),40).values() if '%08x'%t in OWN]; n,cs,P=H[h]
        if not dl: R2[h]=['','the delete it calls is not one of '+str(OWN)]; continue
        K=OWN[dl[0]]; log=[]
        for a in order(n,cs)[:4]:
            if held(cl,a) or a in bp: log.append(a+' row of account B'); continue
            t=TX[a][0] if a in TX else open(src(ent,a),encoding='latin1').read().replace('\r\n','\n'); b=RS.blank(t); L=RS.classdef(b,K)
            if not L: log.append(a+' has no local '+K); continue
            o=L[0][1]; t=t[:o+1]+' public: static void __fastcall operator delete(void*);   // 0x%s\n'%dl[0].upper()+t[o+1:]
            q=T+'/tmp/classdel/'+os.path.basename(src(ent,a)); open(q,'w',encoding='latin1').write(t); ob=q[:-4]+'.obj'
            ok,m=cc(q,ob,flags_of(ent[a]),toolset=ent[a].get('Compiler',''))
            if not ok: log.append(a+' '+m[-150:]); continue
            F=funcs(ob); f=F.get(n); own=[x for x,g in F.items() if not vs_retail(g,int(a,16),X)[0]]
            if not f: log.append(a+' no copy'); continue
            d,tg=vs_retail(f,int(h,16),X); bad=[(s,B.get('%08x'%min(z))) for s,z in tg.items() if B.get('%08x'%min(z)) not in(None,s)]
            if d or bad or not own: log.append('%s %s %s own %s'%(a,d,bad,bool(own))); continue
            R2[h]=[a,'class delete added to %s'%K,n]; open(T+'/tmp/thin/'+os.path.basename(src(ent,h)),'w').write(TH.thin(h,a,n,P)); break
        else: R2[h]=['','; '.join(log)]
        print(h,R2[h])
    json.dump(R2,open(T+'/tmp/classdel.json','w'),indent=0)

# mkin_fn4.py: in/C_TABFN_4 from the drafts nv/fn4: src, hdr + ov, HAND (own names and callee names that change, read from the head's binding pairs against the new objects), KIT, MODEL, rows
import os,re,glob,struct,sys,shutil
sys.path[:0]=[os.environ['N'],os.environ['LT']+'/coordinator']
import census_pairs as CP, decl_check as DC
W=os.environ['W']; L=os.environ['L']; I=L+'/in/C_TABFN_4/'; D=L+'/nv/fn4/'
R=sorted(f[:8] for f in os.listdir(D) if re.fullmatch(r'00[0-9a-f]{6}\.cpp',f))
for k in('src','tests','hdr','ov/engine'): os.makedirs(I+k,exist_ok=True)
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns,=struct.unpack_from('<H',E,pe+6); so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,so+40*q+8) for q in range(ns)]
def off(v):
    for vs,va,rs,ro in SEC:
        if va<=v-0x400000<va+rs: return ro+v-0x400000-va
P,miss=CP.pairs(W,os.environ['S']+'/census/cache',set(R)); print('rows',len(R),'no cache',miss)
P2,m2=CP.pairs(W,L+'/cs/census/cache',set(miss)); P.update(P2); print('still none',m2)
H=[];K=[]
for r in R:
    t=open(D+r+'.cpp').read(); n=re.search(r'^// Leaf: (\?\S+)',t,re.M)[1]; o=P.get(r+'#self')
    open(I+f'src/{r}.cpp','w').write(t)
    s,y=DC.read(D+r+'.obj'); fn=[i for k,i in DC._key(s).items() if str(k[2])==n]; assert len(fn)==1,(r,n)
    d=s[fn[0]]['raw']; a=int(r,16); f0=off(a); bad=0; new=set()
    rel={q for o_,_,_ in s[fn[0]]['rel'] for q in range(o_,o_+4)}
    assert all(d[i]==E[f0+i] for i in range(len(d)) if i not in rel),('bytes',r)
    for q,j,ty in s[fn[0]]['rel']:
        v,=struct.unpack_from('<I',E,f0+q); add,=struct.unpack_from('<I',d,q); tg=(a+q+4+v)&0xffffffff if ty==20 else (v-add)&0xffffffff
        new.add((y[j]['name'],'%08x'%tg))
    if o!=n: H.append((r,o or '?',n,r)); K.append((r,'NAMES','self','self','hand_port',n,r,''))
    old={}
    for a_,t_ in P.get(r,[]): old.setdefault(t_,set()).add(a_)
    for nm,tg in sorted(new):
        for x in old.get(tg,set())-{nm}:
            if nm not in old.get(tg,set()): H.append((r,x,nm,tg))
        if tg not in old and nm[:7]!='__real@': print('new target',r,tg,nm)
    for tg in old:
        if tg not in {x[1] for x in new}: print('gone',r,tg,old[tg])
w=lambda f,h,x:open(I+f,'w').write(h+'\n'+''.join('\t'.join(z)+'\n' for z in x))
w('HAND.tsv','owner\told\tnew\ttarget',H); w('KIT.tsv','address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags',K); w('MODEL.tsv','row',[(r,) for r in R]); open(I+'rows.txt','w').write('\n'.join(R)+'\n')
for h in os.listdir(D+'ov/engine'): shutil.copy(D+'ov/engine/'+h,I+'hdr/'+h); shutil.copy(D+'ov/engine/'+h,I+'ov/engine/'+h)
def T(r,*subs):
    t=open(glob.glob(f'{os.environ["S"]}/wt_cb3_t/rebuild/tests/*/*/*_{r}_test.cpp')[0]).read().replace('\r\n','\n')
    for a,b in subs: assert a in t,(r,a); t=t.replace(a,b)
    open(I+f'tests/{r}.cpp','w').write(t)
T('0041a8d0',('Leaf: Initialise@CSpriteInitialiseView','Leaf: ?Initialise@CSprite@NUISystem@@UAEXXZ'),('#include "engine/CSprite.h"\n',''),('CSpriteInitialiseView','CSprite'))
T('00547160',('#include "engine/CScrollingComponent.h"\n',''),('CScrollingComponentInitialiseView','CScrollingComponent'))
T('0054c250',('void __fastcall sub(CListArrow* arrow){ g_hit=1; }\nvoid __fastcall ChangeCameraAngle(CListArrow* arrow){ sub(arrow); arrow->b18c = 0; }','void __fastcall SpriteInitialise(CListArrow* arrow){ g_hit=1; }\nvoid __fastcall ListArrowInitialise(CListArrow* arrow){ SpriteInitialise(arrow); arrow->b18c = 0; }'),('ChangeCameraAngle(&o)','ListArrowInitialise(&o)'))
T('005540f0',('FableStreamBaseClear_5540f0','SpriteInitialise_5540f0'),('m_length','SpriteGraphicIndex'))
T('004b8680',('CPersistContext_TransferableComponent<ENumAcceptedBoasts>','CPersistContext_TransferableComponent<int>'))

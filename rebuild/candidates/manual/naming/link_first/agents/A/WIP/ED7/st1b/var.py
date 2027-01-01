"""var.py [ROW..] : wrong variants of the texts (one change each) against the new tests, each on an object compiled from the variant; result var/RESULT.tsv (row, variant, result). 'none' = the unchanged text"""
import sys,os,glob; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
K=os.path.dirname(os.path.abspath(__file__)); D=os.path.dirname(K)+'/kit_C_STRONG_1D'
import importlib.util
def tool(k): s=importlib.util.spec_from_file_location('rt'+k[-1],k+'/rt.py'); m=importlib.util.module_from_spec(s); v=sys.argv; sys.argv=['rt.py',k]; s.loader.exec_module(m); sys.argv=v; return m
def src(a): return glob.glob(W+'rebuild/src/compiled/00/ba/*_00ba5260.cpp')[0] if a=='00ba5260' else glob.glob((D if a=='0057de57' else K)+'/st/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
E='engine/'; AR,HT,FC,SW=E+'CQ_ArenaScript.h',E+'CQ_HangingTreeGoodScript.h',E+'NScript_CV_FisticuffsClubScript.h',E+'CV_SwordInTheStoneScript.h'; V=[]
def v(rows,unit,name,*ch): V.extend((a,unit,name,ch) for a in rows.split())
REG='pDSTGame->RegisterTimer()'; DER='pDSTGame->DeregisterTimer(TimerIndex);'; END='(data, game)\n{\n}'
for c,d,h,cls,vm,x,y,off in (('00cfa660','00cfac40',AR,'CQ_ArenaScript','    virtual void RegisterMain();','    CTimer GlobalCrowdTimer;','    CScriptThing Whisper;',0xBC),
 ('00d6ef20','00d782e0',HT,'CQ_HangingTreeGoodScript','    virtual void RegisterMain();','    CCharString ReasonForFailing; // +0x9c','    std::vector<CScriptThing,std::allocator<CScriptThing> > CurrentEnemyVector; // +0xa0',0x60),
 ('00e81f60','00e8b750',FC,'CV_FisticuffsClubScript',' virtual void RegisterMain();',' CTimer Fighter2Timer;',' CScriptThing SFighterOne;',0x8C),
 ('00ed4aa0','00ed7640',SW,'CV_SwordInTheStoneScript','    virtual void RegisterMain();                                         // 0x00ED4B90','    CScriptThing CrowdMemberPullingNull;                                 // +0x70','    CTimer CrowdSwordTimer;                                              // +0x7c',0x54)):
    b=c+' '+d; v(b,c,'none')
    v(b,c,'two members changed over',(h,x+'\n','@@1'),(h,y+'\n',x+'\n'),(h,'@@1',y+'\n'))
    v(c,c,'a plain member is set',('',END,'(data, game)\n{\n    ((char*)this)[%d] = 0;\n}'%off)); v(c,c,'a CScriptThing keeps what lay there',('',': CBaseClass(), PImp() { }',': CBaseClass(), PImp() { ((long*)this)[1] = 1; }'))
    v(d,c,'the class has a destructor of its own',(h,vm,'    virtual ~%s() { }\n'%cls+vm)); v(d,c,'a count block is not released',('','inline CScriptThing::~CScriptThing() { }','inline CScriptThing::~CScriptThing() { ((long*)this)[2] = 0; }'))
    if cls!='CQ_HangingTreeGoodScript': v(c,c,'the timer is not registered',('',REG,'0')); v(d,c,'the timer is not given back',('',DER,'')); v(d,c,'another timer is given back',('',DER,'pDSTGame->DeregisterTimer(TimerIndex + 1);'))
U='00ba5260'; F48='SetupStaticBlocksNoMorph(C3DPrimitive2& mesh_prim'; F50='::SetupStaticBlocks(C3DPrimitive2& mesh_prim'; G1='MeshBase::GetDiffuseTexture(const C3DMeshMaterial* material,\n'; G2='MeshBase::GetBumpTexture(const C3DMeshMaterial* material,\n'
for a,f in (('00ba48f0',F48),('00ba50a0',F50)):
    w=lambda n,x,y,g=f: v(a,U,n,(g,x,y)); v(a,U,'none')
    w('diffuse flag not asked','if(block_info.GetChangeFlags()&1) {','{'); w('bump flag not asked','(block_info.GetChangeFlags()&2)&&','')
    w('no failure without a diffuse stage','else failed=true;',';'); w('second block left out','c_block=1;','c_block=2;'); w('first block without a bump texture','if(stages.BumpTextureStage!=-1)\n        first_block','if(false)\n        first_block'); w('result turned round','return !failed;','return failed;')
    w('diffuse: blank texture of another type','TEXTURE_TYPE_OPAQUE','TEXTURE_TYPE_BUMP',G1); w('bump: nothing instead of the blank texture','return frame_info->GetBlankTexture();','return 0;',G2); w('bump: load flags','get_flags=17','get_flags=1',G2); w('diffuse: waiting not asked',' || block_on_load','',G1); w('diffuse: no failure reported','failed=true;','',G1)
v('00ba48f0',U,'recorded frame stays',(F48,'    mesh_prim.SetRecordedFrame(-1);\n',''))
v('00ba50a0',U,'wrong flag for waiting',(F50,'>>7)','>>6)')); v('00ba50a0',U,'composite surfaces not asked',(F50,'composite_surfaces==0 && ','')); v('00ba50a0',U,'stages not compared',(F50,' && stages==mesh_prim.PeekRecordedTextureStages()','')); v('00ba50a0',U,'already set up is not reported',(F50,'*already_set_up=true;',''))
v('00ba50a0',U,'blank textures forgotten',(F50,'if(stages.UseBlankTextures)','if(false)')); v('00ba50a0',U,'blank: later blocks forgotten',('::SetupStaticBlocksBlankTextures(C3DPrimitive2& mesh_prim','        block_info.BumpTexture=first_block.BumpTexture;\n','')); v('00ba50a0',U,'composed texture not tried for bump',(G2,'if(composite_surfaces)','if(false)'))
S='00775c60'; w=lambda n,x,y: v(S,S,n,(('void CTCShop::OnSerialise'),x,y)); v(S,S,'none')
w('base forgotten','    CTCBase::OnSerialise(context,in_game);\n',''); w('saves outside the game too','if(in_game) {','{'); w('lists changed over','push_back(it->second.Quantity)','push_back(it->second.MaxStock)'); w('first item left out','it=Stock.begin();','it=Stock.begin(); if(it!=end_it) ++it;'); w('default of the special item','-1L);\n            context','0L);\n            context')
w('old stock stays','            Stock.clear();\n',''); w('index 0 taken','def_index>0 &&','def_index>=0 &&'); w('a single name is ignored','size()>0','size()>1'); w('quantity of the default item','                    item.Quantity=current_stock_item_defs_quantity[n];\n',''); w('largest stock of the default item','                    item.MaxStock=current_stock_item_defs_max_stock[n];\n',''); w('first entry wins','Stock[def_index]=item;','if(Stock.find(def_index)==Stock.end()) Stock[def_index]=item;'); w('last name left out','n<current_stock_item_defs_keys.size()','n+1<current_stock_item_defs_keys.size()')
v(S,S,'growing list as before C_USED_2',('','#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE','//'))
H='0057de57'; w=lambda n,x,y: v(H,H,n,('void CTCHeroStats::Prepare',x,y)); v(H,H,'none')
w('marker turned round','if (PeekThing','if (!PeekThing'); w('open fine ignored','fine == 0 && ',''); w('negative fine counts as none','fine == 0','fine <= 0'); w('current region counts too',' && i->first != current_region',''); w('last instead of latest exit','if (i->second.LastTimeExited > most_recent_exit)',''); w('exit time 0 is enough','LastTimeExited > 0','LastTimeExited >= 0'); w('no other region needed','most_recent_exit != 0 && ',''); w('exit time of a wrong frame','GetWorld().GetFrame()','GetWorld().GetFrame() + 1'); w('first region left out','i = OutstandingCrimes.begin();','i = ++OutstandingCrimes.begin();')
if __name__=='__main__':
    T={K:tool(K),D:tool(D)}; W0=K+'/var'; out=[]; done={}
    for n,(a,unit,name,ch) in enumerate(V):
        if A and a not in A: continue
        k=D if a=='0057de57' else K; key=(unit,name,ch); o=W0+'/%s_%d.obj'%(unit,len(done)) 
        if key not in done:
            inc=W0+'/inc_%s_%d'%(unit,len(done)); os.makedirs(inc+'/engine',exist_ok=True); t=open(src(unit),encoding='latin1').read(); H1={}; err=''
            for h in glob.glob(k+'/st/rebuild/include/*/*.h'): H1['engine/'+os.path.basename(h)]=open(h,encoding='latin1').read()
            for at,x,y in ch:
                if at.startswith('engine/'):
                    s=H1.get(at) or open(W+'rebuild/include/'+at,encoding='latin1').read()
                    if x not in s: err='NOT FOUND '+x[:60]
                    H1[at]=s.replace(x,y,1); continue
                p=t.index(at) if at else 0; q=t.find(x,p)
                if q<0: err='NOT FOUND '+x[:60]
                else: t=t[:q]+y+t[q+len(x):]
            for h,s in H1.items(): open(inc+'/'+h,'w',encoding='latin1').write(s)
            c=W0+'/%s_%d.cpp'%(unit,len(done)); open(c,'w',encoding='latin1').write(t); err=err or T[k].obj(c,o,inc); done[key]=(o,err and ' '.join(str(err).split())[-160:])
        o,err=done[key]; r=err or T[k].run(a,o)[0]; out.append('\t'.join((a,name,str(r)))); print(out[-1],flush=True)
    open(W0+'/RESULT%s.tsv'%('_'+A[0] if A else ''),'w').write('row\tvariant\tresult\n'+'\n'.join(out)+'\n')

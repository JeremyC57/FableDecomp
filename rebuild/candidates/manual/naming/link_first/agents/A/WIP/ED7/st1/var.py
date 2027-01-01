"""var.py : wrong variants of the rows' sources against the new tests (one change each); result var/RESULT.tsv. 008a86c0 and 00c1a370 run the compiled object, the others include the source"""
import sys,os,glob,shutil,io,contextlib,subprocess; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
K=os.path.dirname(os.path.abspath(__file__)); os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V; from pathlib import Path
S='rebuild/src/compiled/00/'; P='c1/PKCDefaultFileManager_CloseFile_00c1a370.cpp'; G='8a/CGameScriptInterface_GetAllCreaturesInAreaWithScriptName_008a86c0.cpp'; U='cb/global_ImeUiProcessMessage_00cb48a0.cpp'; R='cb/global_00cb4340_00cb4340.cpp'
T4='40/CLandscapeBackgroundPatch_vectordeletingdestructor_0040ec50.cpp'; T5='53/CLandscapeBackgroundPatch_vectordeletingdestructor_0053e880.cpp'
X=[('008a86c0',G,'none','',''),('008a86c0',G,'box not grown on one side','    br.X += r;\n',''),('008a86c0',G,'box moved instead of grown','    br.Y += r;','    br.Y -= r;'),
('008a86c0',G,'both searches without the name','CThingFilter_HasScriptName(scriptName), found','CThingFilter_None(), found'),('008a86c0',G,'name asked the wrong way round','if (scriptName == "")','if (!(scriptName == ""))'),
('008a86c0',G,'all things, not only AI creatures','->GetAllThingsInRoughArea<CThingAICreature>(box, CThingFilter_None()','->GetAllThingsInRoughArea<CThingAICreatureX>(box, CThingFilter_None()'),
('008a86c0',G,'reserves one less','things.reserve(found.size());','things.reserve(found.size() - 1);'),('008a86c0',G,'size asked before the append','    return things.size();\n','    return found.size();\n'),
('008a86c0',G,'nothing found gives the old size','        return 0;\n','        return things.size();\n'),('008a86c0',G,'first creature left out','it = found.begin(); it != found.end()','it = found.begin() + 1; it < found.end()'),
('00c1a370',P,'none','',''),('00c1a370',P,'unknown key: Find gives 0','    return 3;\n}\n','    return 0;\n}\n'),('00c1a370',P,'line number','<< 65L <<','<< 66L <<'),('00c1a370',P,'zero count not traced','if (file->m_refCount <= 0)','if (file->m_refCount < 0)'),
('00c1a370',P,'no break','        CDebugBreak();\n',''),('00c1a370',P,'handle left open','        CloseHandle(file->m_hFile);\n',''),('00c1a370',P,'record left','        delete file;\n',''),('00c1a370',P,'node left in the map','        m_files.Remove(&key);\n',''),
('00c1a370',P,'Find does not remember the node','            LastFound = node;\n',''),('00c1a370',P,'Remove: other child taken over','        x = y->Left;\n','        x = y->Right;\n'),('00c1a370',P,'Remove: unlinked on the wrong side','            y->Parent->Left = x;','            y->Parent->Right = x;'),
('00c1a370',P,'Remove: predecessor side','        while (y->Left != &Sentinel)\n            y = y->Left;\n',''),('00c1a370',P,'Remove: parent of the child not set','    x->Parent = y->Parent;\n',''),('00c1a370',P,'Remove: root not set','        Root = x;\n','        ;\n'),
('00c1a370',P,'Remove: value not moved','        z->Value = y->Value;\n',''),('00c1a370',P,'Remove: key not moved','        z->Key = y->Key;\n',''),('00c1a370',P,'Remove: no repair','    if (y->Colour == PKCTR_BLACK)\n        DeleteFixup(x);\n',''),
('00c1a370',P,'Remove: repair for a red node','y->Colour == PKCTR_BLACK','y->Colour == PKCTR_RED'),('00c1a370',P,'Remove: node not given back','    PAllocator->Release((PKCTRRedblackNode**)&y);\n',''),('00c1a370',P,'Remove: last node kept','    LastFound = 0;\n',''),
('00cb2f80',U,'none','',''),('00cb2f80',U,'edge of the screen','4 > g_screenWidth','3 > g_screenWidth'),('00cb2f80',U,'place above the caret','-( SizeOfPie / 2 ) + g_CaretInfo.margins.right','-( SizeOfPie / 2 ) + g_CaretInfo.margins.left'),
('00cb2f80',U,'swirl every 200 ms','lastSwirl > 250','lastSwirl >= 250'),('00cb2f80',U,'swirl to 14','swirl > 13','swirl > 14'),('00cb2f80',U,'15 parts','/ 14.0f','/ 15.0f'),('00cb2f80',U,'colour of a point','0x30c0ff','0x30c0fe'),
('00cb2f80',U,'on and off colour changed over','bOn ? gSkinIME.symbolColor : gSkinIME.symbolColorOff','bOn ? gSkinIME.symbolColorOff : gSkinIME.symbolColor'),('00cb2f80',U,'height of the letter','* 0.625f','* 0.6f'),
('00cb2f80',U,'Korean height','fHeight *= 0.8f','fHeight *= 0.9f'),('00cb2f80',U,'points per inch','(96.0f / 72.0f)','(97.0f / 72.0f)'),('00cb2f80',U,'text not centred','- w / 2','- w'),('00cb2f80',U,'text of the off state','g_aszIndicator[0]','g_pszIndicatior'),
('00cb3420',R,'none','',''),('00cb3420',R,'Chang Jie forgotten',' || (g_hklCurrent == _CHT_HKL_NEW_CHANG_JIE)',''),('00cb3420',R,'every language','&& IMEID_LANG(dwId) == LANG_CHT',''),('00cb3420',R,'5.1 in the old table','(dwVer >= MAKEIMEVERSION(5, 1))','(dwVer > MAKEIMEVERSION(5, 1))'),
('00cb3420',R,'5.0 left out','dwVer <= MAKEIMEVERSION(5, 0)','dwVer < MAKEIMEVERSION(5, 0)'),('00cb3420',R,'mapping 0x24 left out','(BYTE)dwMapping <= 0x24','(BYTE)dwMapping < 0x24'),('00cb3420',R,'whole mapping compared','(BYTE)dwMapping == 0x23','dwMapping == 0x23'),
('00cb3420',R,'5.2 left out',' || dwVer == MAKEIMEVERSION(5, 2)',''),('00cb3420',R,'key left open','            RegCloseKey(hkey);\n',''),('00cb3420',R,'value name','"keyboard mapping"','"keyboard mappinh"'),
('0040ec50',T4,'none','',''),('0053e880',T5,'none','',''),
('0053e880',T5,'list with its own destructor body','typedef std::list<long> TSelf;','struct TSelf : std::list<long> { ~TSelf() { _M_node._M_data = 0; } };')]
wk=Path(K+'/var'); wk.mkdir(exist_ok=True); X=[x for x in X if not x[0].startswith('00cb')]; tests={a:open(glob.glob(K+'/st/rebuild/tests/00/*/*_%s_test.cpp'%a)[0]).read() for a in {x[0] for x in X}}
def one(i):
    a,f,n,x,y=X[i]; t=open(K+'/st/'+S+f).read()
    if x:
        if t.count(x)<1: return a,n,'NOT FOUND'
        t=t.replace(x,y,1)
        if 'CThingAICreatureX' in t: t=t.replace('\nlong CGameScriptInterface::GetAll','\nclass CThingAICreatureX : public CThingAICreature { public: static unsigned long __fastcall StatGetTypeFlags() { return 0xf; } };\nlong CGameScriptInterface::GetAll',1).replace('CThingAICreatureX>(box','CThingAICreatureX>(box',1).replace('CThingFilter_None(), found','CThingFilter_None(), *(std::vector<CThingAICreatureX*>*)&found',1)
    d=wk/('w%d'%i); shutil.rmtree(d,ignore_errors=True); (d/'rebuild/include').mkdir(parents=True); p=d/S/f; p.parent.mkdir(parents=True); p.write_text(t); obj=None
    if a in ('008a86c0','00c1a370'):
        fl=['/EHsc'] if a=='00c1a370' else []; obj=str(d/'o.obj'); q=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',str(p),obj]+fl,cwd=W,capture_output=True,text=True,env=dict(os.environ,C32X_TOOLSET='',FABLE_HDR_OVERLAY=K+'/st/rebuild/include'))
        if q.returncode: return a,n,'COMPILE '+q.stdout[-200:].replace('\n',' ')
    else: os.environ['FABLE_HDR_OVERLAY']=str(d/'rebuild/include')
    if a=='00c1a370': os.environ['FABLE_HDR_OVERLAY']=K+'/st/rebuild/include'
    V.use_toolset(''); w=d/'t'; w.mkdir()
    with contextlib.redirect_stderr(io.StringIO()): r=V.behaviour_of(tests[a],a,re.findall(r'(\w*%s\w*(?: PASS)|PASS_%s)'%(a,a),tests[a])[-1],w,V.env(),obj)
    os.environ.pop('FABLE_HDR_OVERLAY',None); shutil.rmtree(d); return a,n,r
L=[]
for i in range(len(X)):
    if A and X[i][0] not in A: continue
    r=one(i); L.append('\t'.join(r)); print(L[-1],flush=True)
open(str(wk)+'/RESULT%s.tsv'%('_'+A[0] if A else ''),'w').write('row\tvariant\tresult\n'+'\n'.join(L)+'\n')

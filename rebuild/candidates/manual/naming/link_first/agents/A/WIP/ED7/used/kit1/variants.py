"""variants.py [LABEL..] : wrong variants of the eight rows; every one has to fail the new test. HEAD = the objects of the head."""
import os,sys,glob,re,shutil; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
K=L7+'kit_C_USED_1/'; I='rebuild/include/engine/'; MAPS='007f5ae0 007f67c0 007f68b0 00914650 00959800'.split(); LISTS='00947eb0 008dcb60'.split(); S_='CThingSearchTools.h'
ANY=[(S_,r'\(thing\.GetTypeFlags\(\)&mask\)==mask',r'(thing.GetTypeFlags()&mask)!=0'),(S_,r'GetTypeFlags\(\)&flags\)==flags',r'GetTypeFlags()&flags)!=0'),(S_,r'\(thing->GetTypeFlags\(\)&mask\)==mask',r'(thing->GetTypeFlags()&mask)!=0')]
X7=[(S_,r'cells\.BRY;\+\+y',r'cells.BRY-1;++y')]
P_='CPersistContext.h'
V={'HEAD':(MAPS+LISTS+['0075e4c0'],None),
 'any bit':(MAPS+LISTS,ANY),
 'mask of the base class':(MAPS+LISTS,[('CThingPhysical.h',r'(StatGetTypeFlags\(\) \{ return) 3;',r'\1 1;'),('CThingAICreature.h',r'return 0x1f;','return 0x0f;'),('CThingCreatureBase.h',r'(StatGetTypeFlags\(\)\{return )15;',r'\g<1>7;'),('CThingObject.h','return 0x807;','return 7;'),('CThingDeadCreature.h','return 0x87;','return 7;')]),
 'first layer only':(MAPS,[(S_,r'layer<NThingMap::MaxLayers',r'layer<1')]),
 'last row of cells missing':(MAPS,X7),
 'no search number':(MAPS[-1:],[(S_,r'who->SetSearchID\(SearchID\);','')]),
 'scan test lost':(LISTS,[(S_,r'temp_thing->IsIncludedInThingScans\(\) && ',''),(S_,r'thing->IsIncludedInThingScans\(\) && filter','filter')]),
 'no binary load':(['0075e4c0'],[(P_,r'traits\.TransferBinaryIn\(\*PLoadStream, value\);','')]),
 'vector without binary load':(['0075e4c0'],[('CPersistContext_TransferC3DVectorSize.h',r'traits\.TransferBinaryIn\(\*PLoadStream, value\);','')]),
 'binary load sets the default':(['0075e4c0'],[(P_,r'traits\.TransferBinaryIn\(\*PLoadStream, value\);','value = defaultValue;')]),
 'binary load reads twice':(['0075e4c0'],[(P_,r'traits\.TransferBinaryIn\(\*PLoadStream, value\);','traits.TransferBinaryIn(*PLoadStream, value);traits.TransferBinaryIn(*PLoadStream, value);')])}
for i,(lab,(rows,ed)) in enumerate(V.items()):
    if A and lab not in A: continue
    st=K+'v/%d'%i; shutil.rmtree(st,ignore_errors=True); shutil.copytree(K+'st/rebuild',st+'/rebuild')
    if ed is None:
        q=glob.glob(st+'/rebuild/tests/00/75/*')[0]; u=open(q).read(); z='static Str* __fastcall ReadString('; assert z in u   # the head's object calls the two readers of long and float, which the new one holds itself
        open(q,'w').write(u.replace(z,'extern "C" void __fastcall ReadFour(void*, void*, char* s, void* to) { memcpy(to, g_bytes + At<long>(s, 4), 4); Chunk(s, 4); }\n'+''.join('#pragma comment(linker, "/alternatename:?TransferBinaryIn@?$CPersistTraits@%s@@QAEXAAVCMemoryDataInputStream@@AA%s@Z=@ReadFour@16")\n'%(k,k) for k in 'JM')+z,1))
        os.makedirs(st+'/on'); [shutil.copy(L7+'w/used/obj/%s.obj'%a,st+'/on/') for a in rows]
    else:
        os.makedirs(st+'/'+I)
        for f,o,n in ed:
            q=st+'/'+I+f; t=open(q if os.path.exists(q) else W+I+f,newline='').read(); t,c=re.subn(o,n,t); assert c,(lab,f,o); open(q,'w',newline='').write(t)
        b=comp(st,rows,st+'/on'); 
        same=[a for a in rows if os.path.exists(st+'/on/%s.obj'%a) and open(st+'/on/%s.obj'%a,'rb').read()[8:]==open(K+'st/on/%s.obj'%a,'rb').read()[8:]]
        if b or same: print('??',lab,'compile failed',[x[0] for x in b],'same object',same)
    r=subprocess.run(['nice','-n','10','python3',os.environ['KEEP']+'/tt7.py',st]+rows,capture_output=True,text=True,env=os.environ)
    got=dict(l.split('\t') for l in open(st+'/tests.tsv').read().splitlines()); print('%-30s'%lab,' '.join('%s:%s'%(a,got.get(a,'?').split()[0]) for a in rows),flush=True); shutil.rmtree(st)

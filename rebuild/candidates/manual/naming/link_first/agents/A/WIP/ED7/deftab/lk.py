"""lk.py : phase6_runtime_boundary.obj and its callee linked together, before and after: the names that stay unresolved"""
import os,sys,re; sys.path[:0]=[os.environ['KEEP']]; sys.argv=sys.argv[:1]; W=os.environ['W'].rstrip('/')+'/'; os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
e=V.env(); V.use_toolset(''); D=os.path.dirname(os.path.abspath(__file__))+'/o/'
def lk(*o):
    k=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/dll','/noentry','/force:unresolved','/out:'+D+'x.dll']+[D+x+'.obj' for x in o],V.toolset_env(e)).stdout
    return set(re.findall(r'unresolved external symbol [^\n]*?\((\?[^)]+)\)',k))|set(re.findall(r'unresolved external symbol (_\w+)',k)),len(re.findall('LNK2005',k))
a,x=lk('old','oldrow'); b,y=lk('phase6_runtime_boundary','phase6_definition_table_boundary','row'); print('before',len(a),'unresolved,',x,'double; after',len(b),'unresolved,',y,'double'); print('only before',a-b); print('only after',b-a); print('CDefStringTable names left open:',[s for s in b if 'SetTable' in s or 'FableSetDef' in s])

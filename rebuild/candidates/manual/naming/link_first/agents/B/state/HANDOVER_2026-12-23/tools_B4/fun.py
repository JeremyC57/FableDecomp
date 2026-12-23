"""fun.py TOOLSET src addr offset workdir flags.. : grade an EH funclet row as verify_and_land does (parent leaf, $L block)"""
import os,sys
R=os.environ['TOOLS_ROOT']; os.chdir(R); sys.path[:0]=[R+'/tools/decomp_pipeline',R+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all']
a_=sys.argv; sys.argv=['x']; import verify_and_land as V, pk_all; sys.argv=a_
from pathlib import Path
ts,src,a,off,wd=sys.argv[1:6]; ex=sys.argv[6:]; V.use_toolset(ts); t=open(src,encoding='utf-8').read(); n=8; ret=pk_all.rd(int(a,16),n)
p=V.funclet_parent_leaf(t)
src=Path(src); Path(wd).mkdir(parents=True,exist_ok=True); r=V.parity_of(V.vc71(t),a,None,ret,Path(wd),V.env(),extra=ex,text_extractor=V.funclet_extractor(int(off),n,ret,p)); print(a,'parent',p,'grade',r[0])

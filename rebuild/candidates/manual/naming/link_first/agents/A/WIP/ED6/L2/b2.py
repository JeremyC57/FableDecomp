"""b2.py DIR : group B: the seven rows with the switch FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY of stlport/fable_map.h"""
import os,sys,glob,re
S=os.environ['S']; R=S+'/lanes/ED2/snap/'; D=sys.argv[1].rstrip('/')+'/'; rows='00d11930 00d2d930 00d4dea0 00d52e90 00d58490 00d5ae70 00d5e0c0'.split()
C='// Used copies: ~pair<const CCharString,CScriptGameResourceObjectScriptedThingBase> and the _M_erase of its map are declared only; the row calls the one _M_erase of Fable.exe, 0x00CD344A, which calls ~pair 0x00CD27B4.\n'
for a in rows:
    q=glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(R):]; t=open(R+q).read(); k='#define FABLE_RETAIL_STLP_MAP\n'; assert t.count(k)==1,a; t=t.replace(k,C+k+'#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY\n'); os.makedirs(os.path.dirname(D+q),exist_ok=True); open(D+q,'w').write(t)
open(D+'rows','w').write('\n'.join(rows)+'\n')

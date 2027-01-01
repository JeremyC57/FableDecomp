"""b5.py DIR : group B final: the seven rows with MERASE_DECL_ONLY, and MAP_INDEX_DECL_ONLY in 00d2d930 00d52e90 (the other five have it); no header change"""
import os,sys,glob
S=os.environ['S']; R=S+'/lanes/ED2/snap/'; D=sys.argv[1].rstrip('/')+'/'; rows='00d6d670 00d77690 00d8abf0 00d8bcd0 00d92940 00d93c30 00d95910 00db97a0 00dbb310 00ddf090 00e25f70'.split(); M='#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY\n'
C='// Map of the scene things (map<CCharString,CScriptGameResourceObjectScriptedThingBase>): _M_erase 0x00CD344A and operator[] 0x00CD3D2E are declared only, so the row calls the one body that Fable.exe has (size code; _M_erase calls ~pair 0x00CD27B4).\n'
for a in rows:
    q=glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(R):]; t=open(R+q).read(); k='#define FABLE_RETAIL_STLP_MAP\n'; assert t.count(k)==1,a
    t=t.replace(k,C+k+'#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY\n'+('' if M in t else M)); os.makedirs(os.path.dirname(D+q),exist_ok=True); open(D+q,'w').write(t)
open(D+'rows','w').write('\n'.join(rows)+'\n')

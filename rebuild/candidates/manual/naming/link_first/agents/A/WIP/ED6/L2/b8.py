"""b8.py DIR : the three rows with a 40-byte deleting destructor of ~pair and a 70-byte _M_erase: _M_erase declared only; 00d29880 (whose ~map is declared only already) also the tree's destructor"""
import os,sys,glob
S=os.environ['S']; R=S+'/lanes/ED2/snap/'; D=sys.argv[1].rstrip('/')+'/'; rows='00d29880 00dc1770 00e27e90'.split()
src=open(S+'/keep/ED6/L2/b5.py').read(); i=src.index("C='"); exec(src[i:src.index('\n',i)])
for a in rows:
    q=glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(R):]; t=open(R+q).read(); k='#define FABLE_RETAIL_STLP_MAP\n'; assert t.count(k)==1,a
    t=t.replace(k,C+k+'#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY\n'+('#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n' if a=='00d29880' else '')); os.makedirs(os.path.dirname(D+q),exist_ok=True); open(D+q,'w').write(t)
open(D+'rows','w').write('\n'.join(rows)+'\n')

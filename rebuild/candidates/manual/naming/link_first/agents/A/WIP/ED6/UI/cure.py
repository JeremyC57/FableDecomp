"""cure.py DIR ROWS.. : trial texts of the LEFT table's kits: shop rows with existing switches, resize rows with a speed region"""
import os,sys,glob
S=os.environ['S']; d=sys.argv[1]; mode=sys.argv[2]; rows=sys.argv[3:]
SW={'a':['FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE','FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22'],'b':['FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE'],
 'l':['FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER','FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27']}
for a in [r for r in rows if r!="0059b79a"]:
    h=glob.glob(S+'/lanes/ED2/snap/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(h,encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n'); i=t.index('\n#define ')+1
    sw=[s for m in mode for s in SW.get(m,[]) if s not in t]; t=t[:i]+''.join('#define %s\n'%s for s in sw)+t[i:]
    p=d+'/'+h.split('/snap/')[1]; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t.replace('\n',nl))
open(d+'/rows','w').write('\n'.join(rows)+'\n')
for a in rows:
    if a=='0059b79a':
        h=glob.glob(S+'/lanes/ED2/snap/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; p=d+'/'+h.split('/snap/')[1]; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'wb').write(open(h,'rb').read())

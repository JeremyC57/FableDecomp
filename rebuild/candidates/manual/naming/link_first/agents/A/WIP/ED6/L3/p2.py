import os,sys
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0])
V={'w/p2':['FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE'],'w/p3':['FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27','FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER']}
for d,s in V.items():
    D=d+'/'; p,t=rd('005a04f7'); k='#define FABLE_RETAIL_STLP_MAP\n'; assert k in t; wr(p,t.replace(k,k+''.join('#define %s\n'%x for x in s),1)); open(D+'rows','w').write('005a04f7\n')

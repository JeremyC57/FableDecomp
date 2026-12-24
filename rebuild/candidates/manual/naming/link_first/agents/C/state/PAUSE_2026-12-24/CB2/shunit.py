import re
d='rebuild/src/compiled/00/76/'
U=d+'NShapeCBasicShape_UpdateSubdivisions_007634e0.cpp'; F=d+'NShape_FractureShape_00763060.cpp'
A=d+'NShape_IsLineIntersectingWithOthersInList_00760020.cpp'; B=d+'NShape_IsTriangleWithPointsInside_00760190.cpp'
rd=lambda p:open(p,newline='').read().replace('\r\n','\n')
u,f,a,b=map(rd,(U,F,A,B))
def body(t,name):
    return re.search(r'^(bool|void) (?:__fastcall|FABLE_FASTCALL) '+name+r'\(.*?^}\n',t,re.S|re.M)
bl=body(a,'IsLineIntersectingWithOthersInList')[0]; bt=body(b,'IsTriangleWithPointsInside')[0]; bf=body(f,'FractureShape')[0]
for n,x in(('FractureShape',bf),('IsTriangleWithPointsInside',bt),('IsLineIntersectingWithOthersInList',bl)):
    m=body(u,n); u=u[:m.start()]+x.replace('__fastcall','FABLE_FASTCALL')+u[m.end():]
u=u.replace('#define FABLE_RETAIL_C2DVECTOR_SQUAREDMAGNITUDE_YX\n','#define FABLE_RETAIL_C2DVECTOR_SQUAREDMAGNITUDE_YX\n#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP\n',1)
open(U,'w',newline='').write(u)

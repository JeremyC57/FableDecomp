import sys,re
r=sys.argv[1];sys.argv=['x']
import tg
s=open('tests/%s.cpp'%r).read();q=tg.run(r,s)
for m in re.finditer(r'case (\d+) ran\n(.*)\nexpected\n(.*)\n',q):
    a,b=m[2],m[3];i=next((k for k in range(min(len(a),len(b))) if a[k]!=b[k]),min(len(a),len(b)));print(m[1],len(a),len(b),i,'\nran ',a[max(0,i-150):i+100],'\nwant',b[max(0,i-150):i+100])

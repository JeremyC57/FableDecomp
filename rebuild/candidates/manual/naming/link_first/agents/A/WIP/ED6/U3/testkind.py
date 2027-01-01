import os,re,glob
S=os.environ['S']; I=S+'/lanes/ED2/snap/rebuild/'
import csv
for a in open(S+'/keep/ED6/U3/rows').read().split():
    q=glob.glob(I+'tests/*/*/*_%s_test.cpp'%a)
    if not q: print(a,'NO TEST'); continue
    t=open(q[0],encoding='latin1').read(); inc=re.findall(r'#\s*include\s*"([^"]+\.cpp)"',t)
    kind='OBJECT(alternatename %d)'%t.count('alternatename') if 'alternatename' in t else 'INCLUDES '+os.path.basename(inc[0]) if inc else 'no link to the row visible'
    ext=len(re.findall(r'^extern\b|^\s*void\s+\w+.*__thiscall',t,re.M))
    print(a,len(t),kind,'| extern',ext,'|',t.split('\n')[0][:110])

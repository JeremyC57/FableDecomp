# addmay.py "comment" ADDR.. : new MAY lines (eight addresses a line, the comment on the last)
import sys
p='tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py'; s=open(p,encoding='utf-8',newline='').read()
c=sys.argv[1]; a=[x.lower().replace('0x','') for x in sys.argv[2:]]; a=[x for x in a if "'%s'"%x not in s]
k="       '004aaee0',   #"; assert s.count(k)==1 and a
L=[a[i:i+8] for i in range(0,len(a),8)]; nl='\r\n' if '\r\n' in s else '\n'
t=''.join('       '+', '.join("'%s'"%x for x in l)+','+('   # '+c if l is L[-1] else '')+nl for l in L)
open(p,'w',encoding='utf-8',newline='').write(s.replace(k,t+k)); print('added',len(a))

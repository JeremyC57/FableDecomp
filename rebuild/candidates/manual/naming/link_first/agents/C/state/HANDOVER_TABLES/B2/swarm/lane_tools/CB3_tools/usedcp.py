# usedcp.py KIT: every copy that stands in README's table "Copies that differ from their landed function at HEAD already": which sections of the same object refer to it (class table, own function, another copy)
import sys,os,re
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
K=sys.argv[1]; t=open(os.environ['KITS']+'/'+K+'/README.md').read(); t=t[t.index('## Copies that differ'):]
for m in re.finditer(r'^\| `(\S+)` \| (0x\w+) \| \d+: (.*?) \|$',t,re.M):
    for r in m[3].split():
        r=r[2:].lower(); s,y=DC.read(f"{os.environ['L']}/b/{K}/_work/obj/{r}.new.obj"); S={m[1],m[1].replace('??_G','??_E')}
        print(r,m[1],'<-',[k[2] for k,i in DC._key(s).items() if not k[1].startswith('.debug') and k[2] not in S and any(y[j]['name'] in S for o,j,x in s[i]['rel'])])

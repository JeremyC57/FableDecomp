import json,re,sys
import os
R=json.load(open('tmp/result.json')); w=sys.argv[1]; n=int(sys.argv[2]) if len(sys.argv)>2 else 30
L=[(a,r) for a,r in sorted(R.items()) if r['verdict'].startswith(w)]; print('##',w,len(L))
for a,r in L[:n]:
    t=r['note']
    if w=='compile': t=' // '.join(re.findall(r'\((\d+)\) : (?:fatal )?error (\w+: [^\n]*?)(?= Z:|$)',t) and [x+' '+y for x,y in re.findall(r'\((\d+)\) : (?:fatal )?error (\w+: [^\n]*?)(?= Z:|$)',t)])
    print(a,t[:int(sys.argv[3]) if len(sys.argv)>3 else 200])

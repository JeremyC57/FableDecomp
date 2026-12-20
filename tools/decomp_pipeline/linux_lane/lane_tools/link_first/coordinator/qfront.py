# qfront.py KIT...: move KITs (in order) to just after the last A-side (non-B_) pending kit at the front, or after the landing kit
import sys,os
S=os.path.dirname(os.path.abspath(__file__))
q=[l for l in open(S+"/landq.txt").read().splitlines() if l.strip()]
done=set(l.split()[0] for l in open(S+"/landq.done").read().splitlines() if l.strip()) if os.path.exists(S+"/landq.done") else set()
ks=sys.argv[1:]; mv=[next(l for l in q if l.split()[0]==k) for k in ks]; rest=[l for l in q if l.split()[0] not in ks]
pend=[k for k,l in enumerate(rest) if l.split()[0] not in done]
i=pend[0]  # landing now
for k in pend[1:]:
    if rest[k].split()[0].startswith("B_"): break
    i=k
rest[i+1:i+1]=mv
open(S+"/landq.txt","w").write("\n".join(rest)+"\n")
print([l.split()[0] for l in rest if l.split()[0] not in done][:6])

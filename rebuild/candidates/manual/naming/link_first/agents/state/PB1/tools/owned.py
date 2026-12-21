# owned.py ADDR... : which pause/inflight/B list holds each address
import re,glob,sys
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
src=glob.glob(S+'/p7_inflight/*.txt')+[S+'/p9_pb1/pause_agentrows.txt',S+'/p9_pb1/pause_binflight.txt',S+'/p9_pb1/pause_bqueued.txt',S+'/gen3/AGENT_ROWS.tsv']
own={}
for f in src:
    for l in open(f):
        for m in re.finditer(r'(?:0x)?([0-9a-fA-F]{8})\b',l):
            own.setdefault(m.group(1).lower(),set()).add(f.split('/')[-1])
held=set('007adb50 006f4c20 00792880 00797c20 004ae200 004c2950 004c4490 00553c00 00630d00 00787f29 006f19a0 006f2350 0056a320 0056a5c0 00765cc0 00768fa0 00466f54 00467445 0046ad59 0046aecc 005c2831 0042b636 0042b677 0042fd58 00655164 0065e17c 008feb05'.split())
for a in sys.argv[1:]:
    a=a.lower(); o=sorted(own.get(a,[]))
    if 0x00900000<=int(a,16)<=0x00bfffff: o.append('B_BAND(open)')
    if a in held: o.append('HELD')
    print(a, ','.join(o) or 'free')

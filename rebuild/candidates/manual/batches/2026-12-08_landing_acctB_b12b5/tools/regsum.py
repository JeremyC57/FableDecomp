import json,sys
for f in sys.argv[1:]:
    t=json.load(open(f)); r=0; out=[]
    for e in t['events']:
        if e[0]=='dag':
            r+=1; ops=[n['op'] for n in e[1]]
            out.append(f"{r}:{len(ops)-2}")
            if 'call' in ops and ops.count('push')==4 and r>5: tail=' '.join(str(o) for o in ops[-12:])
    print(f, ' '.join(out)); print('   region-with-call tail:', tail)

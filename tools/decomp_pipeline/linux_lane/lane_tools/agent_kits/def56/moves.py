#!/usr/bin/env python3
# moves.py <base rec.json> <after rec.json>: status moves (address from to)
import json,sys
a=json.load(open(sys.argv[1])); b=json.load(open(sys.argv[2]))
for k in sorted(set(a)|set(b)):
    x=a.get(k,{}).get("status","-"); y=b.get(k,{}).get("status","-")
    if x!=y: print(f"{k}\t{x}\t{y}")

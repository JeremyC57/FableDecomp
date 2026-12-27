import sys,os,json
sys.path.insert(0,"@SCRATCH@/wt_gen/tools/decomp_pipeline/linux_lane/lane_tools/c2probe"); import c2dbg
src,outp=sys.argv[1:3]
tr,log,run=c2dbg.probe(src,"@SCRATCH@/lanes/CB3/research/inl/inl.py",{},flags=sys.argv[3:],timeout=600)
if tr is None or tr.get("error"): print("ERROR",(log or "")[-2500:],(tr or {}).get("error")); sys.exit(1)
json.dump(tr["events"],open(outp,"w")); print("events",len(tr["events"]))

import os,sys
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
s,y=coff(sys.argv[1])
for x in y.values():
    if x['sec']>0 and x['name'].startswith('?') and (len(sys.argv)<3 or sys.argv[2] in x['name']): print(x['name'])

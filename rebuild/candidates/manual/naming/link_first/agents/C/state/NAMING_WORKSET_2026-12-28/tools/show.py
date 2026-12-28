"""show.py ADDR : every place of one address, unshortened"""
import pickle,sys;I=pickle.load(open('/tmp/claude-0/s/912842151751/scratchpad/tmp1/ws/items.pkl','rb'))[sys.argv[1]]
for k,v in I.items():
    if k!='used': print(k,v)
for s,d in I['used'].items():
    print('USED',d['ev'],s,'kits',d['kits'],'others',d['others'])
    for k,v in d['loc']: print('  ',' '.join(a for a,_ in v),sorted({o for _,o in v})[:3]);[print('      %s:%d %s'%x) for x in k]

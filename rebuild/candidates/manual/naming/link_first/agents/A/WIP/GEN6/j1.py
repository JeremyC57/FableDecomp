exec(open('/'.join(__file__.split('/')[:-1])+'/join.py').read())
print(Counter((N.get(a,['']*4)[3],a in O,grp.get(a,'-').split('|')[0]) for a in c))
with open(L+'/claims_open.tsv','w') as f:
  for a in c:
    if a in O:
      p=O[a]; f.write('\t'.join([a,p[1],p[2],p[3],p[4],p[7],p[9],p[10],p[11][:600],grp.get(a,'-')])+'\n')

"""plan_sim with corrections: start state of 21:33 (C_NSOUND_1 builds again), agents 4 until D1/D4 are done, lag landing -> tree and census, hand compiles on the trial place, C reading time."""
s=open('plan_sim.py').read()
def rep(a,b,n=1):
    global s
    assert s.count(a)==n,(a,s.count(a));s=s.replace(a,b)
rep("st[k]='mainq' if k=='C_NSOUND_1' else 'Cq'","st[k]='pre'")
rep("ev=[];t=0.;c=0","ev=[];t=0.;c=0;free['ag',2]=agents-(2 if START else 0)")
rep("'land':'landed'}","'land':'visq','vis':'landed','fin':'mainq','fin2':'Cq'}")
rep("    landed=lambda k:","    if START:\n        go('C_NSOUND_1','fin',START[0],[]);go('C_GETSUBDEF_1','fin2',START[1],[]);\n    else:\n        st['C_NSOUND_1']='mainq';st['C_GETSUBDEF_1']='Cq'\n    landed=lambda k:")
rep("        if s=='gate':go(k,'store',p['store'],[])","        if s=='gate':go(k,'store',p['store'],[])\n        if s=='land':go(k,'vis',p.get('lag',0),[])\n        if s in('fin','fin2'):free['ag',2]+=1")
# tree wt_cd2 is taken by the second build of C_NSOUND_1 (START[2] minutes), wt_cb3 by C_GETSUBDEF_1
rep("(('bt',4 if oneb and i==2 else K[k]['lane']))","(('bt',4 if oneb and i==2 else TREE.get(k,K[k]['lane'])))") if s.count("(('bt',4 if oneb and i==2 else K[k]['lane']))") else rep("('bt',4 if oneb and i==2 else K[k]['lane'])","('bt',4 if oneb and i==2 else TREE.get(k,K[k]['lane']))")
rep("        go('C_NSOUND_1','fin',START[0],[])","        go('C_NSOUND_1','fin',START[0],[('hv',2),('bt',4)])")
rep("go('C_GETSUBDEF_1','fin2',START[1],[])","go('C_GETSUBDEF_1','fin2',START[1],[('hv',2),('bt',3)])")
# share of tests and hand compiles that needs the trial place
rep("    return dict(hand=hand,test=test,trial=tr,","    z=p.get('ts',0);tr+=z*test+p.get('hs',0)*hand;test*=1-z;hand*=1-p.get('hs',0)\n    return dict(hand=hand,test=test,trial=tr,")
rep("p['c'],[('C',)]","p['c']+p.get('crow',0)*K[k]['n'],[('C',)]")
rep("/60*p['rebuild']","/60*p['rebuild']+(p.get('tree4',0) if x['lane']==4 else 0)")
s=s.replace("if __name__=='__main__':","if 0:")
START=(59,13);TREE={}
exec(compile(s,'fin_sim','exec'))

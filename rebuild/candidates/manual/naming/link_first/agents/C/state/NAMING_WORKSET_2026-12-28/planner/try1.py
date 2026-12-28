from pick import *
H=how();CD=pickle.load(open(BD+'cand1.pkl','rb'));L=improve(CD,H,'patches');pickle.dump(dict(L),open(BD+'log1.pkl','wb'));tally(H)

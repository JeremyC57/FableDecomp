import pickle,collections,re,random
B=pickle.load(open('eng/best_t.pkl','rb'));print(type(B),next(iter(B.items())) if isinstance(B,dict) else '')
L=pickle.load(open('eng/log_t.pkl','rb'));print(type(L),len(L))
it=list(L.items()) if isinstance(L,dict) else L
random.seed(2)
O=[x for x in it if 'asks for' in str(x) or 'fails' in str(x)]
print(len(O))
for x in random.sample(O,min(14,len(O))):print(str(x)[:420])

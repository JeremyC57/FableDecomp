def uu(say,args,init,call,after,cases,**k):
    d=sc(say,args,'',call,after,cases);d['init']=init;d['hand']=dict(d['hand']);d['hand'].update(TXH2);d['hand'].update(k.pop('hand',{}));d['names']=d['names']+['NumberText','NoText','SetWord']+k.pop('names',[]);d['pre']+=NUM+'extern "C" D __fastcall SetWord(D self, D, A1 a) { Set(self, (const char*)a.v[0]); return self; }\n'+k.pop('pre','')
    for f in('side','fill'):d[f]=d[f]+' '+k.pop(f,'')
    d['like']=k.pop('like',[])+d['like'];d['quiet']=d['quiet']+','+k.pop('quiet','');d['tables']=[x for x in d['tables'] if x in k.get('only',d['tables']) and x!='HeroScreen']+k.pop('tables',[]);k.pop('only',0);d['ret']='D'if k.pop('back',0)else'void';d.update(k);return d
TXH2={'?GFIntToWideString@@YI?AVCWideString@@J@Z':('NumberText',0),'??YCCharString@@QAEABV0@PBD@Z':None}
TXH2.update({'??0CCharString@@QAE@XZ':('NoText',0),'??4CCharString@@QAEABV0@PBD@Z':('SetWord',1)})
TXH2={k:v for k,v in TXH2.items() if v}
SPEC['00627400']=uu('an entry for a kind of expression joins the list: with how many there are and a list of its own, or without its arrow when there are none',4,
 'static D title; title = Word("Greetings"); Object* list = Make("the list", 0x400, t_CList); Object* top = Make("top", 0x400, t_CComponent); static D items[3]; NewWords((D)items, 6, set & 7, 11, 1, 12, 2, 13, 3);',
 '{ A4 a = { { (D)&title, (D)list->at, (D)items, (D)top->at } }; Subject(self, 0, a); }','EndWords((D)items, "items");',
 [('',6,'three expressions'),('',2,'one'),('',0,'none'),('UI_SELECTION_ARROW_RIGHT=0',0,'none, and the entry has no arrow')],like=[('strstr(name, "_LIST_")','CList')])

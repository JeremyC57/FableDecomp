import os; exec(open(os.environ['L']+'/gsd/sweep.py').read())
M='+CTHING_HASTC_MATERIALISED'; PR='#pragma optimize("s", on)\n'
b,e='Categories.begin()','Categories.end()'
sweep('005bf654',[['',M],['',(b,'((CCategory**)this)[8]'),(e,'((CCategory**)this)[9]'),(b+', '+e,'((CCategory**)&Categories)[0], ((CCategory**)&Categories)[1]'),(b+', '+e,'*(CCategory**)&Categories, Categories.end()')],['',(PR,PR+'#pragma optimize("y", off)\n'),('OnItemAdded(item.GetDefGlobalIndex()','OnItemAdded(item.DefIndex')]],stop=False,top=12)

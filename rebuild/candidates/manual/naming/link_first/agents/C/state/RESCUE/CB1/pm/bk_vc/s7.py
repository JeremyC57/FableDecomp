import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s6.py').read().replace('sweep(vs)','pass'))
from show import show
show(dict(vs)['l_def'])

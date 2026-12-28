import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s6.py').read().replace('sweep(vs)','pass'))
from show import show
show(L1.replace(O,g('NORMALISE_UNPAREN')),(0,))

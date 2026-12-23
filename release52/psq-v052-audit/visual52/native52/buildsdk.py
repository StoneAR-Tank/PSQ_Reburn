from env52 import *
import sys
s=Path('../src52/sdk.py').read_text().replace('f152d80eb9e211c63e0808ac70f23068d33ffdff1700d37558b298e87e4ad149','208258b0b36744d86270e9aa983168fe9786e8c012fa3251350e6d3d01970a1d')
Path('upstream_sdk.py').write_text(s)
run('python','upstream_sdk.py','lib52')

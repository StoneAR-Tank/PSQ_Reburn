# v0.51 packaging supplement

These are the additional B06 release recipes used after the original source snapshot. Run from the shape-speed050 working directory with Python assertions enabled. Requires the verified v0.5 B04 G017 archives and indexes, upstream release tooling and catalogs, SDK, Caprica, the verified B06 PSC check output and both compiled B06 framework plugins. None of those external inputs are bundled here.

Run inputs.py, variants.py, pack.py and routes.py in that order on a fresh staging directory. SexLab variants compile from PSC with a legacy layout backend. The previous package supplies translation strings and verification baselines. Standard mode uses its own compiler rules for equipment selection and recovery. OStim retains its existing separate scripts. Only the public archives should be distributed to players.

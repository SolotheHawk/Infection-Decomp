# a stand-in for the `toml` package decomp-permuter imports: load() and loads() over the standard library's
# tomllib (read-only, which is all the permuter needs), so nothing has to be installed
import tomllib


def load(f):
    if hasattr(f, "read"):
        data = f.read()
        if isinstance(data, bytes):
            data = data.decode()
        return tomllib.loads(data)
    with open(f, "rb") as g:
        return tomllib.load(g)


def loads(s):
    return tomllib.loads(s)

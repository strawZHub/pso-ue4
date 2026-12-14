"""Check the launcher's file list yourself (no extra packages, Python 3.8+).

    python verify_file_list.py                 -> is the server's file list signed by the server owner (strawZ)?
    python verify_file_list.py "<game folder>"  -> ...and does every file in that folder match it (SHA-256)?
    add --164 to check the 1.6.4 list instead (launcher build 36+: "PSO-FILES-164", /launcher/manifest4, "sig4")

This is the same check launcher build 28 makes before it downloads anything: the text below
("PSO-FILES-1", then every file as path<TAB>size<TAB>sha256, sorted, then the launcher the server hands out)
must carry an ECDSA P-256 signature made with the server owner's private key. The public key is FILES_PUB in
psolauncher.c and below (since launcher build 28; builds 26/27 used the server owner's key).
"""
import hashlib, json, os, ssl, sys, urllib.request

SERVER = "play.pso-ue4.com"
# build 29+: the server owner's key (strawZ, fingerprint 06A6 D22A 465F 22A1) - the only key the launcher trusts
FILES_PUB = "69b94607842639cece2586248fbf3b221fdd38361d92d8122816bf1c72cdfcf8e45c3988860fdb90de4dfc070abecea863a9e8f0ca12eec776ccdc620cdccc3e"

P = 0xffffffff00000001000000000000000000000000ffffffffffffffffffffffff
N = 0xffffffff00000000ffffffffffffffffbce6faada7179e84f3b9cac2fc632551
B = 0x5ac635d8aa3a93e7b3ebbd55769886bc651d06b0cc53b0f63bce3c3e27d2604b
G = (0x6b17d1f2e12c4247f8bce6e563a440f277037d812deb33a0f4a13945d898c296,
     0x4fe342e2fe1a7f9b8ee7eb4a7c0f9e162bce33576b315ececbb6406837bf51f5)

def add(a, b):
    if a is None: return b
    if b is None: return a
    if a[0] == b[0]:
        if (a[1] + b[1]) % P == 0: return None
        l = (3 * a[0] * a[0] - 3) * pow(2 * a[1], -1, P) % P
    else:
        l = (b[1] - a[1]) * pow(b[0] - a[0], -1, P) % P
    x = (l * l - a[0] - b[0]) % P
    return (x, (l * (a[0] - x) - a[1]) % P)

def mul(k, pt):
    r = None
    while k:
        if k & 1: r = add(r, pt)
        pt = add(pt, pt); k >>= 1
    return r

def ecdsa_ok(pub, msg, sig):
    x, y = int(pub[:64], 16), int(pub[64:], 16)
    r, s = int(sig[:64], 16), int(sig[64:], 16)
    if not (0 < r < N and 0 < s < N) or (y * y - (x ** 3 - 3 * x + B)) % P:
        return False
    e = int(hashlib.sha256(msg).hexdigest(), 16)
    w = pow(s, -1, N)
    pt = add(mul(e * w % N, G), mul(r * w % N, (x, y)))
    return pt is not None and pt[0] % N == r

def main():
    v164 = "--164" in sys.argv                                # the 1.6.4 list: same rules, own header and signature field
    if v164: sys.argv.remove("--164")
    route, head, sigf = ("manifest4", "PSO-FILES-164", "sig4") if v164 else ("manifest3", "PSO-FILES-1", "sig3")
    ctx = ssl.create_default_context()                       # the certificate is checked, like the launcher does
    req = urllib.request.Request(f"https://{SERVER}/launcher/{route}", headers={"User-Agent": "pso-verify-file-list/1"})   # Cloudflare in front of the server refuses Python's own name
    man = json.loads(urllib.request.urlopen(req, context=ctx, timeout=30).read())
    files = sorted(man["files"], key=lambda f: f["p"])
    text = head + "\n" + "".join(f"{f['p']}\t{f['s']}\t{f['h2']}\n" for f in files)
    if man.get("self"):
        text += f"@launcher\t{man['self']['s']}\t{man['self']['h2']}\n"
    ok = bool(man.get(sigf)) and ecdsa_ok(FILES_PUB, text.encode(), man[sigf])   # "sig3" / "sig4" = the owner's signature
    print(f"version {man['version']}: {len(files)} files, owner signature {'VALID' if ok else 'MISSING OR INVALID'}")
    if man.get("self"):
        print(f"launcher the server hands out: {man['self']['s']} bytes, SHA-256 {man['self']['h2']}")
    if len(sys.argv) > 1 and ok:
        bad = 0
        for f in files:
            p = os.path.join(sys.argv[1], *f["p"].split("/"))
            if not os.path.isfile(p):
                print("  missing:", f["p"]); bad += 1; continue
            h = hashlib.sha256()
            with open(p, "rb") as fh:
                for chunk in iter(lambda: fh.read(1 << 20), b""):
                    h.update(chunk)
            if h.hexdigest() != f["h2"]:
                print("  DIFFERENT:", f["p"]); bad += 1
        print("all files match the signed list" if not bad else f"{bad} file(s) don't match")
    return 0 if ok else 1

if __name__ == "__main__":
    sys.exit(main())

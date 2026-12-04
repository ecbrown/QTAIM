#!/usr/bin/env python3
"""Generate tests/data/ints_reference.txt with libcint (through PySCF).

Reference data only: nothing in the library links or imports libcint. The AO map between libcint and libqtaim is
analytic, not fitted: spherical shells are identical (both unit normalised, p ordered x,y,z, l >= 2 ordered m = -l..l);
Cartesian shells share the ordering and libqtaim's unit-normalised component (a,b,c) equals the libcint function times
sqrt((2l+1)!! / (4 pi (2a-1)!!(2b-1)!!(2c-1)!!)) for l >= 2 (and 1 for l = 0, 1).

Usage: python tools/gen_ints_reference.py tests/data/ints_reference.txt
"""
import math
import random
import sys

import numpy as np
import pyscf
from pyscf import gto

MAX_SAMPLES = 120


def dfact(n):
    p = 1.0
    while n > 1:
        p *= n
        n -= 2
    return p


def cart_scale(l):
    if l < 2:
        return [1.0] * (1 if l == 0 else 3)
    out = []
    for a in range(l, -1, -1):
        for b in range(l - a, -1, -1):
            c = l - a - b
            out.append(math.sqrt(dfact(2 * l + 1) / (4 * math.pi * dfact(2 * a - 1) * dfact(2 * b - 1) * dfact(2 * c - 1))))
    return out


def contract_normalise(l, prims):
    s = 0.0
    for ai, ci in prims:
        for aj, cj in prims:
            s += ci * cj * (2 * math.sqrt(ai * aj) / (ai + aj)) ** (l + 1.5)
    return [(a, c / math.sqrt(s)) for a, c in prims]


def emit(fh, name, atoms, shells, cart, forced, nrandom, seed):
    """atoms: [(symbol, Z, xyz)], shells: [(atom, l, [(exp, coef)])] sorted by atom, then l."""
    shells = [(a, l, contract_normalise(l, p)) for a, l, p in shells]
    assert shells == sorted(shells, key=lambda s: (s[0], s[1]))
    labels = ["%s%d" % (sym, i + 1) for i, (sym, _, _) in enumerate(atoms)]
    basis = {}
    for i, lab in enumerate(labels):
        basis[lab] = [[l] + [[a, c] for a, c in p] for a, l, p in shells if a == i]
    mol = gto.Mole()
    mol.atom = [(labels[i], atoms[i][2]) for i in range(len(atoms))]
    mol.basis = basis
    mol.unit = "Bohr"
    mol.cart = bool(cart)
    mol.spin = sum(z for _, z, _ in atoms) % 2
    mol.verbose = 0
    mol.build()
    assert mol.nbas == len(shells)
    for k, (a, l, p) in enumerate(shells):
        assert mol.bas_atom(k) == a and mol.bas_angular(k) == l
        assert np.allclose(mol.bas_exp(k), [x for x, _ in p], rtol=1e-15, atol=0)
    loc = mol.ao_loc_nr()
    nao = int(loc[-1])
    scale = np.ones(nao)
    if cart:
        for k, (_, l, _) in enumerate(shells):
            scale[loc[k]:loc[k + 1]] = cart_scale(l)
    sfx = "_cart" if cart else "_sph"
    fh.write("case %s %d %d %d %d\n" % (name, cart, len(atoms), len(shells), nao))
    for _, z, xyz in atoms:
        fh.write("atom %d %.17g %.17g %.17g\n" % ((z,) + tuple(xyz)))
    for a, l, p in shells:
        fh.write("shell %d %d %d %s\n" % (a, l, len(p), " ".join("%.17g %.17g" % x for x in p)))
    for tag, key in (("S", "int1e_ovlp"), ("T", "int1e_kin"), ("V", "int1e_nuc")):
        m = mol.intor(key + sfx) * np.outer(scale, scale)
        vals = [m[i, j] for i in range(nao) for j in range(i, nao)]
        fh.write("%s %d\n" % (tag, len(vals)))
        for i in range(0, len(vals), 4):
            fh.write(" ".join("%.17g" % v for v in vals[i:i + 4]) + "\n")
    rng = random.Random(seed)
    n = len(shells)
    quartets = list(forced)
    while len(quartets) < len(forced) + nrandom:
        q = tuple(rng.randrange(n) for _ in range(4))
        size = 1
        for s in q:
            size *= loc[s + 1] - loc[s]
        if size <= 20000:
            quartets.append(q)
    fh.write("quartets %d\n" % len(quartets))
    for q in quartets:
        blk = mol.intor("int2e" + sfx, shls_slice=sum(((s, s + 1) for s in q), ()))
        for axis, s in enumerate(q):
            shp = [1, 1, 1, 1]
            shp[axis] = -1
            blk = blk * scale[loc[s]:loc[s + 1]].reshape(shp)
        flat = np.ascontiguousarray(blk).ravel()
        if flat.size <= MAX_SAMPLES:
            idx = list(range(flat.size))
        else:
            big = np.argsort(-np.abs(flat))[:MAX_SAMPLES // 3]
            idx = sorted(set(int(i) for i in big) | set(rng.sample(range(flat.size), MAX_SAMPLES - len(big))))
        fh.write("q %d %d %d %d %d %d\n" % (q + (flat.size, len(idx))))
        for i in range(0, len(idx), 4):
            fh.write(" ".join("%d %.17g" % (k, flat[k]) for k in idx[i:i + 4]) + "\n")
    print(name, "nao", nao, "quartets", len(quartets), flush=True)


def ladder_shells():
    """s..i on three non-collinear atoms."""
    return [
        (0, 0, [(71.6, 0.15), (13.0, 0.53), (3.53, 0.44)]),
        (0, 2, [(0.8, 1.0)]),
        (0, 4, [(1.1, 0.6), (0.45, 0.5)]),
        (0, 6, [(0.9, 1.0)]),
        (1, 0, [(0.42, 1.0)]),
        (1, 1, [(2.9, 0.155), (0.68, 0.6), (0.22, 0.39)]),
        (1, 3, [(1.3, 1.0)]),
        (1, 5, [(0.75, 1.0)]),
        (2, 0, [(3.4, 0.15), (0.62, 0.53), (0.17, 0.44)]),
        (2, 1, [(1.0, 1.0)]),
        (2, 2, [(1.6, 0.4), (0.5, 0.7)]),
    ]


def tight_shells():
    """Heavy-atom core exponents next to a light, diffuse neighbour."""
    return [
        (0, 0, [(1.2e7, 0.0008), (1.8e6, 0.006), (4.1e5, 0.031), (1.1e5, 0.12), (3.7e4, 0.31), (1.3e4, 0.47),
                (5.2e3, 0.25)]),
        (0, 0, [(610.0, 1.0)]),
        (0, 0, [(0.11, 1.0)]),
        (0, 1, [(8.9e4, 0.002), (2.1e4, 0.018), (6.8e3, 0.092), (2.6e3, 0.29)]),
        (0, 1, [(95.0, 1.0)]),
        (0, 2, [(2.4e3, 0.05), (720.0, 0.3), (280.0, 0.7)]),
        (0, 3, [(150.0, 1.0)]),
        (0, 4, [(40.0, 1.0)]),
        (1, 0, [(13.0, 0.02), (1.96, 0.14), (0.44, 0.48), (0.12, 0.5)]),
        (1, 1, [(0.8, 1.0)]),
        (1, 2, [(1.0, 1.0)]),
    ]


def main():
    out = sys.argv[1]
    bent = [("C", 6, (0.0, 0.0, 0.0)), ("N", 7, (1.9, 0.35, -0.4)), ("O", 8, (-0.7, 1.75, 1.1))]
    one = [("C", 6, (0.3, -0.2, 0.1))] * 1 + [("N", 7, (0.3, -0.2, 0.1001)), ("O", 8, (9.0, -7.0, 8.0))]
    heavy = [("Xe", 54, (0.01, -0.02, 0.03)), ("H", 1, (1.7, 2.1, -1.3))]
    # shell indices of ladder_shells: 0 s(A) 1 d(A) 2 g(A) 3 i(A) 4 s(B) 5 p(B) 6 f(B) 7 h(B) 8 s(C) 9 p(C) 10 d(C)
    ladder_q = [(0, 0, 0, 0), (3, 3, 3, 3), (3, 3, 0, 0), (3, 0, 3, 0), (7, 7, 7, 7), (3, 7, 2, 6), (7, 2, 6, 1),
                (2, 2, 2, 2), (2, 2, 7, 7), (3, 7, 3, 7), (6, 6, 6, 6), (5, 9, 5, 9), (0, 4, 8, 5), (3, 8, 4, 0),
                (1, 10, 6, 9)]
    tight_q = [(0, 0, 0, 0), (0, 0, 8, 8), (0, 8, 0, 8), (3, 3, 3, 3), (3, 0, 9, 8), (5, 5, 5, 5), (6, 6, 6, 6),
               (7, 7, 7, 7), (7, 10, 0, 8), (7, 7, 0, 0), (5, 10, 6, 9), (2, 8, 2, 8)]
    with open(out, "w") as fh:
        fh.write("# libcint reference via PySCF %s; generator tools/gen_ints_reference.py\n" % pyscf.__version__)
        emit(fh, "ladder_sph", bent, ladder_shells(), 0, ladder_q, 45, 1)
        emit(fh, "ladder_cart", bent, ladder_shells(), 1, ladder_q[:1] + ladder_q[2:4] + ladder_q[5:9] + ladder_q[11:], 25, 2)
        emit(fh, "near_far_sph", one, ladder_shells(), 0, ladder_q, 30, 3)
        emit(fh, "tight_sph", heavy, tight_shells(), 0, tight_q, 40, 4)
        emit(fh, "tight_cart", heavy, tight_shells(), 1, tight_q, 20, 5)
        fh.write("end\n")


if __name__ == "__main__":
    main()

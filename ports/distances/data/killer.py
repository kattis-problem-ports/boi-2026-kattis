#!/usr/bin/python3

# The whole input is the pair (n, k), so this generator only emits its
# arguments -- all the work is in *choosing* them.
#
# Every known construction for this task has the same shape: an anchor point
# at (0, N), a run of i collinear points on the x-axis (contributing C(i,2)
# integer distances), of which `rem` sit on Pythagorean legs of N (k =
# C(i,2) + rem), and n-1-i "junk" points parked far away.  The two ways this
# goes wrong are
#
#   (a) the i-rem *filler* points on the axis, which are supposed to be at
#       non-integer distance from the anchor, accidentally land on a
#       Pythagorean leg of N -- one extra integer pair per collision;
#   (b) a junk point accidentally sits at integer distance from the
#       structure or from another junk point.
#
# Both are number-theoretic accidents that depend on the anchor constant N,
# on whether legs are consumed largest- or smallest-first, and on where the
# fillers start.  So no single (n, k) catches them all.  The values below
# were chosen by sweeping ~2100 instantiations of that construction (15
# anchor constants x leg order x filler strategy x 8 junk layouts) across all
# 166750 valid inputs, and greedily picking inputs that break the most
# distinct constructions -- see data_generation/variants3.cpp.
#
# n=90 k=904 and n=99 k=4105 additionally break submissions/*/veikko.cpp,
# whose fillers start just above the smallest leg it generated and therefore
# run straight into the next one.

import sys

def cmdlinearg(name, default=None):
    for arg in sys.argv:
        if arg.startswith(name + "="):
            return arg.split("=")[1]
    if default is None:
        print("missing parameter", name)
        sys.exit(1)
    return default

n = int(cmdlinearg('n'))
k = int(cmdlinearg('k'))
print(n, k)

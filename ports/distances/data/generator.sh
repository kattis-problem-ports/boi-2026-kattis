#!/usr/bin/env bash

. ../../../testdata_tools/gen.sh

use_solution antti_full.cpp

compile killer.py

samplegroup
sample_manual sample01

group group1 11
limits maxn=4
tg_manual ../data_source/group1
tc sample01

group group2 4
limits k_max=1
tg_manual ../data_source/group2
tc n1_k0
tc n2_k1
tc n3_k3
tc n4_k6

group group3 6
limits k_zero=1
tg_manual ../data_source/group3
tc n1_k0
tc n2_k0
tc n3_k0
tc n4_k0

group group4 19
limits k_le_n=1
tg_manual ../data_source/group4
include_group group3
tc n2_k1
tc n3_k1
tc sample01
tc n3_k3
tc n4_k1
tc n4_k2
tc n4_k3
tc n4_k4
tc n89_k37 killer n=89 k=37

group group5 22
limits k_le_n2_8=1
tg_manual ../data_source/group5
include_group group3
tc n4_k1
tc n98_k97
tc n98_k98
tc n99_k98
tc n99_k99
tc n100_k1
tc n100_k5
tc n100_k100
tc n89_k37
tc n90_k904 killer n=90 k=904
tc n100_k1109 killer n=100 k=1109

group group6 38
include_group group1 group2 group3 group4 group5
tg_manual ../data_source/group6
tc n99_k4105 killer n=99 k=4105
tc n97_k1510 killer n=97 k=1510
tc n95_k2132 killer n=95 k=2132
tc n85_k1042 killer n=85 k=1042
tc n53_k407 killer n=53 k=407
tc n100_k4281 killer n=100 k=4281

#!/usr/bin/env bash

PPATH=$(realpath ..)

. ../../../testdata_tools/gen.sh

use_solution antti_full.cpp

samplegroup
sample_manual sample01

group group1 11
limits maxn=4
tg_manual ../data_source/group1
tc sample01

group group2 4
limits k_max=1
tg_manual ../data_source/group2
# Reuse tests from group1 with k = n(n-1)/2
tc n1_k0
tc n2_k1
tc n3_k3
tc n4_k6

group group3 6
limits k_zero=1
tg_manual ../data_source/group3
# Reuse tests from group1 with k = 0
tc n1_k0
tc n2_k0
tc n3_k0
tc n4_k0

group group4 19
limits k_le_n=1
tg_manual ../data_source/group4
include_group group3
# Reuse tests from group1 with 0 < k <= n
tc n2_k1
tc n3_k1
tc sample01
tc n3_k3
tc n4_k1
tc n4_k2
tc n4_k3
tc n4_k4

group group5 22
limits k_le_n2_8=1
tg_manual ../data_source/group5
include_group group3
# Reuse tests from group1 with k <= n(n-1)/8 (n4_k1 is the only one not covered by group3)
tc n4_k1
# Reuse tests from group4 satisfying k <= n(n-1)/8 (n >= 98 so n(n-1)/8 >= 1188)
tc n98_k97
tc n98_k98
tc n99_k98
tc n99_k99
tc n100_k1
tc n100_k5
tc n100_k100

group group6 38
include_group group1 group2 group3 group4 group5
tg_manual ../data_source/group6

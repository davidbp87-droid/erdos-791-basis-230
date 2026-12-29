#!/usr/bin/env python3
"""Independent verification (implementation 1, pure Python, from definition)."""
import json, sys
A = [0,1,3,4,5,8,14,20,26,32,38,44,50,56,62,65,66,67,69,70,141,143,150,151,158,160]
assert len(A) == 26 and len(set(A)) == 26 and A == sorted(A) and A[0] == 0
sums = {a + b for a in A for b in A}
missing = [x for x in range(231) if x not in sums]
assert not missing, missing
assert 231 not in sums  # range of this witness is exactly 230
L, H = A[:20], A[20:]
assert {a + b for a in L for b in L} == set(range(0, 141))
assert {a + b for a in L for b in H} == set(range(141, 231))
# negative controls: corrupted witnesses must fail
def covers(B, N):
    s = {a + b for a in B for b in B}
    return all(x in s for x in range(N + 1))
assert not covers(A[:-1], 230)                 # drop largest element
assert not covers([x if x != 160 else 161 for x in A], 230)  # shift largest
assert not covers([x if x != 70 else 71 for x in A], 230)    # shift cluster edge
assert not covers(A, 231)                       # one past the range
# known restricted basis sanity: covers 228, not 229
K = [0,1,3,4,6,10,13,15,21,29,37,45,53,61,69,77,85,93,99,101,104,108,110,111,113,114]
assert covers(K, 228) and not covers(K, 229)
print("VERIFY PASS: |A|=26, A+A covers [0,230], 231 not in A+A; negative controls fail as required")
print(json.dumps({"A": A, "range": 230, "size": 26}))

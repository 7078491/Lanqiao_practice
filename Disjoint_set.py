"""
并查集:
路径压缩
"""

# 并查集: 修改数组
# hash八成
n = int(input())
vis = [0] * n
A = [int(i) for i in input().split()]
for a in A:
    while vis[a] == 1:
        a += 1
    vis[a] = 1
    print(a, end = " ")
    

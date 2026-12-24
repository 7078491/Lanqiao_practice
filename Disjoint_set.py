"""
并查集:
路径压缩
def find(x, fn):
    # 并查集: 迭代式路径压缩
    while fn[x] != x:
        fn[x] = fn[fn[x]]
        x = fn[x]
    return (x, fn)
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
    
# 并查集: 蓝桥A梦与空手道
n, m, k = map(int, input().split())
An = [0] + list(map(int, input().split()))
# An[0] 表示测力计计数.
fn = [i for i in range(n+2)]
# 尚未断裂的木板与对应编号.设为0的表示断了
def find(x):
    # 并查集: 迭代式路径压缩
    # x为板子序号, fn是未断板子统计数组
    while fn[x] != x:
        # 板子断掉跳出循环
        fn[x] = fn[fn[x]]
        x = fn[x]
    return x
for _ in range(m):
    x, y = map(int, input().split())
    # 选择第x块板子,攻击伤害为y,攻击m次
    cur = find(x)
    while cur > 0 and y > 0:
        if An[cur] > y:
            # 木板没断
            An[cur] -= y
            y = 0
        else:
            # 打断了,累计
            y -= An[cur]
            An[cur] = 0
            fn[cur] = find(cur-1)
            cur = fn[cur]
    if y > 0:
        # 计数增加
        An[0] += y        
all_broken = all(An[i] == 0 for i in range(1, n+1))
# all(): python内置函数,判定给出迭代对象元素是否全真
if all_broken or An[0] >= k:
    print("YES")
else:
    print("NO")
print(*An[1:n+1])



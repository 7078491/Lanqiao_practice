"""差分与前缀和"""

# 前缀和: 树木维护
n, m = map(int, input().split())
# 树有n棵 查询m个
An = list(map(int, input().split()))
# 每棵树维护费用
region = []
for _ in range(m):
    L, R = map(int, input().split())
    region.append((L, R))
# 输出 m 次查询对应维护开销.prefix前缀和数组
prefix = [0] * (n+1)
# 前缀和，prefix[0]=0，prefix[i] = An[0..i-1] 的和
for i in range(1, n+1):
    prefix[i] = prefix[i-1] + An[i-1]
for i in range(m):
    L, R = region[i]
    ans = prefix[R] - prefix[L-1]
    print(ans)

# 伪差分: 树木打药
n, m = map(int, input().split())
# n 所有树的数量 m 种区间数
region = []
costs = []
for _ in range(m):
    L, R, c = map(int, input().split())
    region.append((L, R))
    costs.append(c)
ans = 0
for i in range(len(region)):
    L, R = region[i]
    c = costs[i]
    cost = (R - L + 1) * c
    ans += cost
print(ans)

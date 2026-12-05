"""差分与前缀和"""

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

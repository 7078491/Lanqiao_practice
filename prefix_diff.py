"""差分与前缀和"""

# =================== 前缀和 ==========================
# 模拟,前缀和: 其他元素乘积
# ans[i] = pre_mul[i-1] * suf_mul[i+1] (前后缀积
def pre_suf_mul():
    n = int(input())
    An = [0] +list(map(int, input().split()))
    ans = [0] * (n+1)
    pre_mul = [1] * (n+2)
    suf_mul = [1] * (n+2)
    # 前缀积, 后缀积
    for i in range(1, n+1):
        pre_mul[i] = pre_mul[i-1] * An[i]
    for i in range(n, 0, -1):
        suf_mul[i] = suf_mul[i+1] * An[i]
    for i in range(1, n+1):
        ans[i] = pre_mul[i-1] * suf_mul[i+1]
    print(*ans[1:n+1])    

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

# =================== 差分 ==========================
# 差分典例: 重新排序
# 对m个查询统一处理. 用cnt[i]记录a[i]被查询次数
# a[i]的贡献为 cnt[i] * a[i]. 
# 为最大化贡献,对a[i]和cnt[i]按大小重新排序
# 对cnt[]用差分数组优化
n = int(input())
An = [0] * (n+1)
cnt = [0] * (n+1)
diff = [0] * (n+2)
An[1:n+1] = list(map(int, input().split()))
m = int(input())
ans1, ans2 = 0, 0
for _ in range(m):
    L, R = map(int, input().split())
    # 对差分数组两端操作+-1,等价于对所有区间内的cnt[i]加1
    diff[L] += 1
    diff[R+1] -= 1
cur = 0
for i in range(1, n+1):
    # 利用diff[...]还原cnt[],复杂度更低
    cur += diff[i]
    cnt[i] = cur
    ans1 += An[i] * cur
    # 原来求到的和
An[1:n+1] = sorted(An[1:n+1])
# seg = An[1:n+1]
# seg.sort() 原地排序，占内存小
# An[1:n+1] = seg
cnt[1:n+1] = sorted(cnt[1:n+1])
for i in range(1, n+1):
    ans2 += An[i] * cnt[i]
    # 重新排序后求到的和
print(ans2 - ans1)

# 标准差分: 彩灯问题
n, q = map(int, input().split())
An = [0] + list(map(int, input().split()))
# 哨兵 An[0] = 0, diff[1] = a[1] 天然成立
diff = [0] * (n+2)
for i in range(1, n+1):
    diff[i] = An[i] - An[i-1]
for _ in range(q):
    l, r, x = map(int, input().split())
    # 一维差分左加右减
    diff[l] += x
    diff[r+1] -= x
res = []
cur = 0
# 前缀和还原输出
for i in range(1, n+1):
    cur += diff[i]
    if cur <= 0:
        res.append(0)
    else:
        res.append(cur)
print(*res)

# 差分: 区间更新
out = []
while True:
    try:
        line = input()
        if not line.strip():
            continue
        n, m = map(int, line.split())
    except EOFError:
        break
    # 上面读数据
    An = [0] * (n + 2)
    a = list(map(int, input().split()))
    # An是方便操作的数组. a为原始读入数组.
    An[1:n+1] = a
    diff = [0] * (n+3)
    for _ in range(m):
        x, y, z = map(int, input().split())
        # x, y 区间左右 z 被加的数
        diff[x] += z
        diff[y+1] -= z
        # 差分数组记录
    cur = 0
    for i in range(1, n+1):
        cur += diff[i]
        An[i] += cur
    out.append(' '.join(str(An[i]) for i in range(1, n + 1)))

print('\n'.join(out))
"""差分与前缀和"""
import sys
# =================== 前缀和 ==========================
# 模拟,前缀和: 其他元素乘积
# ans[i] = pre_mul[i-1] * suf_mul[i+1]前后缀积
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

# 两两之积求和
n = int(input())
An = [0] + list(map(int, input().split()))
S = 0
s1 = sum(Ai for Ai in An[1:])
s2 = sum(Ai * Ai for Ai in An[1:])
# 法一：求和公式 S = Ai和平方 - Ai平方和 // 2
S = (s1 * s1 - s2) // 2
# 法二：前缀和循环
suffix = 0
for i in range(n, 0, -1):
    S += An[i] * suffix
    suffix += An[i]
print(S)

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

# 二维前缀和: 领地选择
import sys
def solve():
    input_data = sys.stdin.read().split()
    if not input_data:
        return
    n, m, c = map(int, input_data[:3])
    Anxm = [[0] * (m + 1) for _ in range(n + 1)]
    idx = 3
    for i in range(1, n + 1):
        # 提取行引用，减少 Anxm[i][j] 这样的二次索引查找
        row = Anxm[i]
        prev_row = Anxm[i - 1]
        for j in range(1, m + 1):
            val = int(input_data[idx])
            idx += 1
            # 累加当前值并直接计算二维前缀和
            row[j] = prev_row[j] + row[j - 1] - prev_row[j - 1] + val
    Max = -10**18 # 使用足够小的整数
    x, y = 0, 0
    limit_x = n - c + 2
    limit_y = m - c + 2
    for x1 in range(1, limit_x):
        x2 = x1 + c - 1
        # 提取行引用到局部变量
        row_x2 = Anxm[x2]
        row_x1_1 = Anxm[x1 - 1]
        for y1 in range(1, limit_y):
            y2 = y1 + c - 1
            # 直接提取四个角的值
            v1 = row_x2[y2]
            v2 = row_x1_1[y2]
            v3 = row_x2[y1 - 1]
            v4 = row_x1_1[y1 - 1]
            ans = v1 - v2 - v3 + v4
            if ans > Max:
                Max = ans
                x, y = x1, y1
    # 输出首都左上角坐标
    print(x, y)

# 二维前缀和+按位贡献: 234的和
def count_digits(n, target):
    """
    计算 0 ~ n 中，数字 target 出现的总次数。
    利用了类似二维前缀和的“分块容斥”思想。
    """
    if n <= 0:
        return 0
    total_cnt = 0
    p = 1  
    # 当前考察的数位：1(个位), 10(十位), 100(百位)...
    while p <= n:
        # 把数字拆分为三块：高位块、当前位、低位块
        high = n // (p * 10)   # 高位
        cur = (n // p) % 10    # 当前位
        low = n % p            # 低位
        # 核心容斥逻辑：
        # 1. 高位整块贡献
        if cur < target:
            total_cnt += high * p
        elif cur == target:
            # 高位整块 + 低位零头 + 1（当前位本身）
            total_cnt += high * p + low + 1
        else:
            # 高位整块 + 进位后的额外一整块
            total_cnt += (high + 1) * p
        p *= 10
    return total_cnt

def solve():
    # 1. 读入 l 和 r（兼容空格和空行）
    input_data = sys.stdin.read().split()
    if not input_data:
        return
    l = int(input_data[0])
    r = int(input_data[1])
    total_sum = 0
    targets = [2, 3, 4]
    # 2. 遍历目标数字，利用容斥求区间贡献
    for x in targets:
        # 区间 [l, r] 内数字 x 的次数 = [0, r] 的次数 - [0, l-1] 的次数
        times = count_digits(r, x) - count_digits(l - 1, x)
        # 题目要求的是所有 2 的和、3 的和、4 的和，所以直接乘以 x
        total_sum += times * x
    print(total_sum)

# 二维前缀和: 典


# 二维前缀和: ROG
def main():
    input = sys.stdin.readline
    n, m = map(int, input().split())
    mod = 998244353

    A = [input().strip() for _ in range(n)]

    # R 的二维前缀和：preR[i][j] = 行 0..i-1、列 0..j-1 中 R 的个数
    preR = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(n):
        row = A[i]
        pi, pi1 = preR[i], preR[i + 1]
        s = 0
        for j in range(m):
            if row[j] == 'R':
                s += 1
            pi1[j + 1] = pi[j + 1] + s

    # 从下往上，g_row[j] = 第 i 行及以下、第 j 列及右侧的 G 数
    g_row = [0] * (m + 1)
    ans = 0
    for i in range(n - 1, -1, -1):
        row = A[i]
        s = 0
        for j in range(m - 1, -1, -1):
            if row[j] == 'G':
                s += 1
            g_row[j] += s          # 关键：累加，而不是赋值
            if row[j] == 'O':
                r = preR[i + 1][j + 1]   # 左上 R 数
                ans = (ans + r * g_row[j]) % mod

    print(ans % mod)

main()

# =================== 差分 ==========================
# 一维差分递推公式: diff[i] = An[i] - An[i-1]
n, m = map(int, input().split())
An = [0] + list(map(int, input().split()))
diff = [0] * (n+2)
for _ in range(m):
    l, r, d = map(int, input().split())
    diff[l] += d
    diff[r+1] -= d
cur = 0
for i in range(1, n+1):
    cur += diff[i]
    An[i] += cur
print(*An[1:])
# 一维差分典例: 重新排序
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
    # 利用diff[...]还原cnt[]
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

# 标准一维差分: 彩灯问题
n, q = map(int, input().split())
An = [0] + list(map(int, input().split()))
# 哨兵 An[0] = 0, diff[1] = a[1] 天然成立
diff = [0] * (n+2)
for i in range(1, n+1):
    # 差分数组初始化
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

# 一维差分: 商品库存管理
n, m = map(int, input().split())
diff = [0] * (n+2)
cnt = [0] * (n+1)
region = []
for _ in range(m):
    L, R = map(int, input().split())
    region.append((L, R))
    diff[L] += 1
    diff[R+1] -= 1
cur = 0
for i in range(1, n+1):
    cur += diff[i]
    cnt[i] = cur
base = 0
pre = [0] * (n+1)
for i in range(1, n+1):
    if cnt[i] == 0:
        base += 1
    pre[i] = pre[i-1] + (1 if cnt[i] == 1 else 0)
for L, R in region:
    ans = base + pre[R] - pre[L-1]
    print(ans)

# 一维差分: 劳动植树
n, m = map(int, input().split())
diff = [0] * (n+2)
An = [0] * (n+1)
for _ in range(m):
    l, r = map(int, input().split())
    diff[l] += 1
    diff[r+1] -= 1
cur = 0
for i in range(1, n+1):
    cur += diff[i]
    An[i] += cur
print(*An[1:n+1])

# 一维差分: 区间更新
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

# 小明的秘制胶囊
n, k = map(int, input().split())
diff = [0] * (n+2)
# n : 糖数 k: 特效胶囊时间
events = []
for _ in range(n):
    # 时刻t. 与含糖量v 持有糖分每秒-1,同时可以吸收1糖分
    t, v = map(int, input().split())
    events.append((t, 1))
    events.append((t + v, -1))

events.sort()
points = []
i = 0
cur = 0
while i < len(events):
    time = events[i][0]
    delta = 0
    while i < len(events) and events[i][0] == time:
        delta += events[i][1]
        i += 1
    cur += delta
    points.append((time, cur))
# 构建有效段 [start, end) 高度 height
segs = []
for j in range((len(points))):
    start = points[j][0]
    height = points[j][1]
    if j + 1 < len(points):
        end = points[j+1][0]
        if height > 0:
            segs.append((start, end, height))
if not segs:
    print(0)
    sys.exit()
starts = [s for s, e, h in segs]
ends = [e for s, e, h in segs]
heights = [h for s, e, h in segs]
m = len(segs)
area = [0] * (m+1)
for i in range(m):
    area[i+1] = area[i] + heights[i] * (ends[i] - starts[i])
    # 求每段矩形面积
import bisect
def F(x):
    # 二分查找,求面积积分
    pos = bisect.bisect_right(starts, x) - 1
    if pos < 0:
        return 0
    if x >= ends[pos]:
        return area[pos+1]
    return area[pos] + heights[pos] * (x - starts[pos])

ans = 0
cand = set()
# 窗口生成，加入段起点和对应终点-k
for s, e, h in segs:
    cand.add(s)
    cand.add(e - k)
for L in cand:
    w = F(L + k) - F(L)
    if w > ans:
        ans = w
print(ans)

# 二维差分递推公式: diff[i][j] = An[i][j] - An[i-1][j] - An[i][j-1] + An[i-1][j-1]
# 二维区间修改: 设左下右上对应(x1,y1)(x2,y2),区间修改为:
# diff[x1][y1] += d
# diff[x1][y2+1] -= d
# diff[x2+1][y1] -= d
# diff[x2+1][y2+1] += d 

# 二维差分: 棋盘 lanqiaoOJ 3533
n, m = map(int, input().split())
An = [[0] * (n+2) for _ in range(n+2)]
diff = [[0] * (n+2) for _ in range(n+2)]
def insert(x1, y1, x2, y2):
    diff[x1][y1] ^= 1
    diff[x1][y2+1] ^= 1
    diff[x2 + 1][y1] ^= 1
    diff[x2 + 1][y2 + 1] ^= 1 
for _ in range(m):
    x1, y1, x2, y2 = map(int, input().split())
    insert(x1, y1, x2, y2)
for i in range(1, n+1):
    for j in range(1, n+1):
        An[i][j] = diff[i][j] + An[i-1][j] + An[i][j-1] - An[i-1][j-1]
        print(An[i][j] & 1, end="")
        # &1等价于%2,但位运算更快
    print()
# 等价代码: 
n, m = map(int, input().split())
diff = [[0] * (n+2) for _ in range(n+2)]
def insert(x1, y1, x2, y2):
    diff[x1][y1] ^= 1
    diff[x1][y2+1] ^= 1
    diff[x2 + 1][y1] ^= 1
    diff[x2 + 1][y2 + 1] ^= 1 
for _ in range(m):
    x1, y1, x2, y2 = map(int, input().split())
    insert(x1, y1, x2, y2)
for i in range(1, n+1):
    for j in range(1, n+1):
        diff[i][j] ^= diff[i-1][j] ^ diff[i][j-1] ^ diff[i-1][j-1]
        print(diff[i][j], end="")
    print() # 每行结束换行

# 二维差分
n, m, q = map(int, input().split())
diff = [[0 for _ in range(m+2)] for _ in range(n+2)]
# 维护一个足够大的矩阵存结果. row读矩阵每列,依次存入
A = [[0 for _ in range(m+2)] for _ in range(n+2)]
for i in range(1, n+1):
    row = list(map(int, input().split()))
    for j in range(1, m+1):
        A[i][j] = row[j-1]
for i in range(1, n+1):
    for j in range(1, m+1):
        diff[i][j] = A[i-1][j-1] - A[i-1][j] - A[i][j-1] + A[i][j]

for i in range(q):
    x1, y1, x2, y2, d = map(int, input().split())
    diff[x1][y1] += d
    diff[x1][y2+1] -= d
    diff[x2+1][y1] -= d
    diff[x2+1][y2+1] += d 
for i in range(1, n+1):
    for j in range(1, m+1):
        # 二维前缀和还原公式
        A[i][j] = diff[i][j] + A[i-1][j] + A[i][j-1] - A[i-1][j-1]
# 输出有效范围
for i in range(1, n+1):
    print(*A[i][1:m+1])

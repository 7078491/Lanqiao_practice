"test! 蓝桥杯专用测试文件"
import sys
# 小明的秘制胶囊
n, k = map(int, input().split())
# n : 糖数 k: 特效胶囊时间
events = []
for _ in range(n):
    # 时刻t. 与含糖量v 持有糖分每秒-1,同时可以吸收1糖分
    t, v = map(int, input().split())
    # 记录起止时刻和发挥作用糖数量
    events.append((t, 1))
    events.append((t + v, -1))
events.sort()
points = []
i = 0
cur = 0
# 发挥作用糖数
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

# 差分：搭雪人
n = int(input())
# 人数n
intervals = []
coords = set()
for _ in range(n):
    l, r = map(int, input().split())
    intervals.append((l, r))
    coords.add(l)
    coords.add(r+1)
pos = sorted(coords)
m = len(pos)
idx = {v: i for i, v in enumerate(pos)}
# 利用字典和集合实现起止点离散化收集
diff = [0] * (m+1)
for l, r in intervals:
    diff[idx[l]] += 1
    diff[idx[r+1]] -= 1
ans = [-1] * (n+1)
# ans[k] 表示第一次有人数达到k的时间
cur = 0
for i in range(m):
    cur += diff[i]
    if 1 <= cur <= n and ans[cur] == -1:
        ans[cur] = pos[i]
        # 按时间先后对答案数组分别赋值
for i in range(1, n+1):
    print(ans[i])
    print()

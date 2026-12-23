""" 
二叉树: 
满二叉树或完全二叉树满足:
    设一棵完全二叉树有k个节点,且root = 1
        1. 对 p > 1: 父节点为 p / 2.
        2.  若 2 * p > k,p没有孩子;
            当 2 * p + 1 > k 时没有右孩子.
        3. 若节点p有孩子: 左孩子为2*p, 右孩子为2*p+1
有 先序遍历，中序遍历，后序遍历 三种遍历方式

二分法：
int Bsearch(int *p, int n, int x){
    // 用二分法实现查找数组元素x
    // 已知数组p顺序排好.(可以结合排序算法使用)
    int *l = p, *r = p + n - 1;
    while(l <= r){
        int *mid = l + (r - l) / 2;
        if(*mid == x){
            // 1.找到返回;2.中间小目标在右;3.类似,目标在左
            return mid - p;
        }else if(*mid < x){
            l = mid + 1;
        }else if(*mid > x){
            r = mid - 1;
        }
    }
    return -1;
}
"""

# ========================== 二叉树 =======================================
N = 100
# 定义二叉树结构体
class Node:
    def __init__(self):
        self.v = ''
        self.ls = 0
        self.rs = 0
tree = [Node() for _ in range(N)]

def print_tree(u):
    if u:
        # 依次打印节点u, 搜索左右孩子
        print(tree[u].v, end = '')
        print_tree(tree[u].ls)
        print_tree(tree[u].rs)

tree[5].v, tree[5].ls, tree[5].rs = 'A', 7, 3
tree[7].v, tree[7].ls, tree[7].rs = 'B', 2, 0
tree[3].v, tree[3].ls, tree[3].rs = 'C', 9, 6
tree[2].v = 'D' 
tree[9].v = 'E'
tree[6].v = 'F' 
root = 5
print_tree(root)
print()

# 子树的大小 lanqiaoOJ 3526
"""
有n个节点完全m叉树 
求节点k的子树的节点数.
以节点k为根子树数: n - k * m + m
三种情况.
对节点k: 最左孩子编号(k-1)*m + 2
        如果是满的, 最右孩子编号k*m + 1
1. 节点k在最底层
2. 节点k不在最底层且k左右孩子都有
3. 节点k不在最底层,只有左孩子
"""
t = int(input())
for _ in range(t):
    n, m, k = map(int, input().split())
    ans = 1 # 点k本身
    ls, rs = k, k # 从k开始 找左右孩子
    while True:
        # 本层的最左和最右
        ls = (ls - 1) * m + 2
        rs = rs * m + 1
        if ls > n:
            # 情况1.找到底了
            break
        if rs >= n:
            # 情况3.孩子不满, 加上需要加的数
            ans += n - ls + 1
            break
        # 本层全满.
        ans += rs - ls + 1
    print(ans)
    
# ========================== 二分法 =======================================
# 二分查找
def binary_search(Pn, x):
    # 假定Pn是单调递增的数组,可以结合排序算法使用
    n = len(Pn)
    l = 0
    r = n - 1
    while(l <= r):
        mid = (l + r) // 2
        if Pn[mid] == x:
            return mid
        elif Pn[mid] < x:
            l = mid + 1
        else: # Pn[mid] > x
            r = mid - 1
    return -1

# 二分求m次方根
n, m = map(int, input().split())
l = 0.0
r = float(n)
for i in range(100):
    # 100次二分精度足够高.保留7位小数
    mid = (l + r) / 2
    if mid ** m < n:
        l = mid
    else:
        r = mid
print(f"{l:.7f}")

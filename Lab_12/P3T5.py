import sys
from P1T1 import Graph, edges_g1


def dfs_iterative(graph, start, trace=False):
    visited = set()
    stack = [start]
    order = []

    while stack:
        v = stack.pop()
        if v in visited:
            continue
        visited.add(v)
        order.append(v)
        for nb in reversed(graph.neighbors(v)):
            if nb not in visited:
                stack.append(nb)
        if trace:
            print(f"pop {v} -> stack = {stack}")

    return order


g = Graph()
for u, v in edges_g1:
    g.add_edge(u, v)

print("Iterative DFS from A:")
order = dfs_iterative(g, 'A', trace=True)
print("Order:", order)

# Path graph of 5000 vertices comparison
path_g = Graph()
for i in range(4999):
    path_g.add_edge(str(i), str(i + 1))

print("Recursion limit:", sys.getrecursionlimit())
print("Iterative path DFS count:", len(dfs_iterative(path_g, '0')))

try:
    vis, ord_r = set(), []
    # Recursive DFS will typically hit RecursionError at ~1000 frames
    def _dfs_r(v):
        vis.add(v)
        ord_r.append(v)
        for nb in path_g.neighbors(v):
            if nb not in vis:
                _dfs_r(nb)
    _dfs_r('0')
except RecursionError as e:
    print("Recursive path DFS failed:", e)
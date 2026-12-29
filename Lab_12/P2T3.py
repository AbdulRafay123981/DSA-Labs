from collections import deque
from P1T1 import Graph, edges_g1


def bfs_paths(graph, start):
    distance = {start: 0}
    parent = {start: None}
    queue = deque([start])

    while queue:
        v = queue.popleft()
        for nb in graph.neighbors(v):
            if nb not in distance:
                distance[nb] = distance[v] + 1
                parent[nb] = v
                queue.append(nb)

    return distance, parent


def shortest_path(graph, start, target):
    distance, parent = bfs_paths(graph, start)
    if target not in parent:
        return None

    path = []
    cur = target
    while cur is not None:
        path.append(cur)
        cur = parent[cur]
    path.reverse()
    return path


g = Graph()
for u, v in edges_g1:
    g.add_edge(u, v)

# 1. Distances from 'A'
dist, _ = bfs_paths(g, 'A')
print("Distances from A:", dist)

# 2. Shortest path A -> G
path_ag = shortest_path(g, 'A', 'G')
print("Shortest path A -> G:", path_ag, "| Edges:", len(path_ag) - 1 if path_ag else None)

# 3. Isolated vertex 'H'
g.add_vertex('H')
print("Shortest path A -> H:", shortest_path(g, 'A', 'H'))

# 4. Level by level
levels = {}
for v, d in dist.items():
    levels.setdefault(d, []).append(v)
for d in sorted(levels):
    print(f"Level {d}: {' '.join(sorted(levels[d]))}")
from collections import deque
from P1T1 import Graph, edges_g1


def bfs(graph, start, s=False):
    visited = {start}
    queue = deque([start])
    order = []
    while queue:
        v = queue.popleft()
        order.append(v)
        for nb in graph.neighbors(v):
            if nb not in visited:
                visited.add(nb)
                queue.append(nb)
        if s:
            print(f'visit {v} -> queue = {list(queue)}')
    return order

def bfslist(graph, start):
    visited = {start}
    queue = [start]
    order = []
    while queue:
        v = queue.pop(0)
        order.append(v)
        for nb in graph.neighbors(v):
            if nb not in visited:
                visited.add(nb)
                queue.append(nb)
        print(f'visit {v} -> queue = {list(queue)}')
    return order

def bfs_E3(graph, start):
    visited = set()
    queue = deque([start])
    order = []
    while queue:
        v = queue.popleft()
        visited.add(v)
        order.append(v)
        for nb in graph.neighbors(v):
            if nb not in visited:
                queue.append(nb)
        print(f'visit {v} -> queue = {list(queue)}')
    return order


g = Graph()
for u, v in edges_g1:
        g.add_edge(u, v)
        
print('Order:', bfs(g, 'A', s=True))
print('--------------------------------------->')
print('Order:', bfs(g, 'G', s=True))
print('--------------------------------------->')
print('Order:', bfslist(g, 'A'))
print('--------------------------------------->')
print('Order:', bfs_E3(g, 'A'))
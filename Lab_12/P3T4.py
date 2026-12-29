from P1T1 import Graph, edges_g1


def dfs_recursive(graph, v, visited, order):
    visited.add(v)
    order.append(v)
    for nb in graph.neighbors(v):
        if nb not in visited:
            dfs_recursive(graph, nb, visited, order)


def dfs_times(graph, start):
    visited = set()
    disc = {}
    fin = {}
    timer = [0]

    def visit(v):
        visited.add(v)
        timer[0] += 1
        disc[v] = timer[0]
        for nb in graph.neighbors(v):
            if nb not in visited:
                visit(nb)
        timer[0] += 1
        fin[v] = timer[0]

    visit(start)
    return disc, fin


g = Graph()
for u, v in edges_g1:
    g.add_edge(u, v)

visited, order = set(), []
dfs_recursive(g, 'A', visited, order)
print("DFS order:", order)

disc, fin = dfs_times(g, 'A')
print("Vertex | Disc | Fin")
for v in sorted(disc):
    print(f"   {v}   |  {disc[v]:2d}  |  {fin[v]:2d}")
from P1T1 import Graph, edges_g1


def connected_components(graph):
    visited = set()
    components = []

    def dfs(v, comp):
        visited.add(v)
        comp.append(v)
        for nb in graph.neighbors(v):
            if nb not in visited:
                dfs(nb, comp)

    for v in sorted(graph.adj):
        if v not in visited:
            comp = []
            dfs(v, comp)
            components.append(comp)

    return components


def has_cycle(graph):
    visited = set()

    def visit(v, parent):
        visited.add(v)
        for nb in graph.neighbors(v):
            if nb not in visited:
                if visit(nb, v):
                    return True
            elif nb != parent:
                return True
        return False

    for v in sorted(graph.adj):
        if v not in visited and visit(v, None):
            return True
    return False


# 1. Graph G3
g3 = Graph()
for u, v in [('A', 'B'), ('B', 'C'), ('D', 'E')]:
    g3.add_edge(u, v)
g3.add_vertex('F')
comps = connected_components(g3)
print("G3 components:", comps, "| Count:", len(comps))

# 2. G1 cycle check
g1 = Graph()
for u, v in edges_g1:
    g1.add_edge(u, v)
print("G1 has cycle:", has_cycle(g1))  # e.g., A - B - E - F - C - A

# 3. Remove E-F from G1
g1.adj['E'].remove('F')
g1.adj['F'].remove('E')
print("G1 without E-F has cycle:", has_cycle(g1))
edge_count = sum(len(g1.adj[v]) for v in g1.adj) // 2
print(f"Vertices: {len(g1.adj)}, Edges: {edge_count} (Tree / acyclic)")
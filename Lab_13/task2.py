# Lab 13 - Part 2: Minimum Spanning Tree
# Task 2: Kruskal's Algorithm with Union-Find

edges_g2 = [
    (4, 'A', 'B'),
    (2, 'A', 'C'),
    (6, 'B', 'C'),
    (3, 'B', 'D'),
    (7, 'C', 'E'),
    (5, 'D', 'E'),
    (9, 'D', 'F'),
    (1, 'E', 'F'),
    (8, 'C', 'D')
]

vertices = ['A', 'B', 'C', 'D', 'E', 'F']


class DisjointSet:
    def __init__(self, vertices):
        self.parent = {v: v for v in vertices}
        self.rank = {v: 0 for v in vertices}

    def find(self, v):
        # Path compression: point each visited vertex directly to its root.
        if self.parent[v] != v:
            self.parent[v] = self.find(self.parent[v])

        return self.parent[v]

    def union(self, a, b):
        root_a = self.find(a)
        root_b = self.find(b)

        # Both vertices already belong to the same set.
        if root_a == root_b:
            return False

        # Union by rank: attach the shorter tree below the taller tree.
        if self.rank[root_a] < self.rank[root_b]:
            self.parent[root_a] = root_b
        elif self.rank[root_a] > self.rank[root_b]:
            self.parent[root_b] = root_a
        else:
            self.parent[root_b] = root_a
            self.rank[root_a] += 1

        return True


def kruskal(vertices, edges, stop_early=True):
    mst = []
    total = 0
    checked = 0
    decisions = []
    ds = DisjointSet(vertices)

    for w, u, v in sorted(edges):
        checked += 1

        if ds.union(u, v):
            mst.append((u, v, w))
            total += w
            decisions.append((w, u, v, "Accepted"))
        else:
            decisions.append((w, u, v, "Rejected (would form a cycle)"))

        # A spanning tree with V vertices has exactly V - 1 edges.
        if stop_early and len(mst) == len(vertices) - 1:
            break

    skipped = len(edges) - checked
    return mst, total, decisions, checked, skipped


def display_mst(mst, total):
    for u, v, w in mst:
        print(f"{u} - {v}: {w}")

    print("Total weight:", total)
    print("Number of edges:", len(mst))


if __name__ == "__main__":
    print("TASK 2 - EXERCISE 1: FULL KRUSKAL DRY RUN")
    print("Sorted edges:")

    for w, u, v in sorted(edges_g2):
        print(f"{u} - {v}: {w}")

    # Do not stop early here: every edge must be classified for the dry run.
    mst, total, decisions, checked, skipped = kruskal(
        vertices, edges_g2, stop_early=False
    )

    print("\nEdge decisions:")
    for w, u, v, decision in decisions:
        print(f"{u} - {v} (weight {w}): {decision}")

    print("\nTASK 2 - EXERCISE 2: MINIMUM SPANNING TREE")
    display_mst(mst, total)
    print("V - 1:", len(vertices) - 1)
    print("Edges = V - 1:", len(mst) == len(vertices) - 1)

    print("\nTASK 2 - EXERCISE 3: EARLY STOPPING")
    early_mst, early_total, _, checked, skipped = kruskal(
        vertices, edges_g2, stop_early=True
    )
    print("Edges checked:", checked)
    print("Edges skipped without checking:", skipped)
    print("MST total:", early_total)

    print("\nTASK 2 - EXERCISE 4: DISCONNECTED GRAPH")
    # Removing E-F and D-F isolates vertex F.
    disconnected_edges = [
        edge for edge in edges_g2
        if set(edge[1:]) not in ({"E", "F"}, {"D", "F"})
    ]

    partial_mst, partial_total, _, _, _ = kruskal(
        vertices, disconnected_edges, stop_early=True
    )

    display_mst(partial_mst, partial_total)

    if len(partial_mst) != len(vertices) - 1:
        print("Graph is disconnected: a spanning tree does not exist.")
    else:
        print("Graph is connected: an MST exists.")

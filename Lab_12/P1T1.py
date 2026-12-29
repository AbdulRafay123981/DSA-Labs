class Graph:
 def __init__(self, directed=False):
   self.adj = {}
   self.directed = directed
 def add_vertex(self, v):
   if v not in self.adj:
      self.adj[v] = []
 def add_edge(self, u, v):
    #Add U:
    self.add_vertex(u)
    #Add V:
    self.add_vertex(v)
    #Add v to adj[u]:
    self.adj[u].append(v)
    #Add u to adj[v]:
    if self.directed == False:
     self.adj[v].append(u)
       
 def neighbors(self, v):
   return sorted(self.adj[v]) # sorted -> same order for everyone

 def display(self):
   for v in sorted(self.adj):
    print(f'{v}: {self.neighbors(v)}')
     
def to_matrix(g):
  order = sorted(g.adj)
  index = {v: i for i, v in enumerate(order)}
  matrix = [[0] * len(order) for _ in order]
  for u in g.adj:
      for v in g.adj[u]:
          matrix[index[u]][index[v]] = 1
  return order,matrix

def degree(g,v):
    return len(g.adj[v])
  
def DisplayMatrix(order, matrix):
    print('  '+'  '.join(order))
    for name,row in zip(order,matrix):
        print(name + '  '+'  '.join(str(x) for x in row))
    

edges_g1 = [('A', 'B'), ('A', 'C'), ('B', 'D'), ('B', 'E'),('C', 'F'), ('E', 'F'), ('D', 'G')]
g = Graph(directed=True)
for u, v in edges_g1:
       g.add_edge(u, v)
g.display()
order,matrix =to_matrix(g)
DisplayMatrix(order,matrix)


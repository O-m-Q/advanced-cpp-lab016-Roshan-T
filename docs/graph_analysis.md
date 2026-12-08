# Advanced Graph Algorithms Lab

## Core concepts
This assignment focuses on directed graphs, traversal methods, and strongly connected components.

### Required methods
Students should implement:
- addVertex O(1)
- addEdge O(1)
- removeVertex O(V + E)
- removeEdge O(1)
- containsVertex O(1)
- containsEdge O(1)
- neighbors O(E log E)
- weight O(1)
- inDegree O(V + E)
- outDegree O(V + E)
- bfs O(V + E)
- dfs O(V + E)
- hasPath O(V + E)
- shortestPath O(V + E)
- stronglyConnectedComponents O(V + E)
- isStronglyConnected O(V + E)

## Analysis questions
Explain:
- the difference between BFS and DFS;
BFS goes my levels, exploring one level completely before moving to the next, DFS picks one path and explores all of its path, recursively.
- why SCC detection is useful in dependency graphs and social networks;
SCCs can help us determine where vertices depend on eachother (cirular) and in social networks it can help us see who has mutual connections.
- how adjacency maps improve lookup and update operations;
adjacency maps help us lookup a vertex and find it's neighbor and it's weight in O(1) time.
- the complexity of traversal and SCC computation;
Done above.
- how shortest-path algorithms differ from simple reachability checks.
They have to account for weight.
## Writing prompt
Describe when a directed graph is more suitable than an undirected graph, and explain how SCCs reveal the structure of strongly connected regions in a network.

A digraph is chosen when dependency matters, and udigraph doesn't account for dependency. SCC's show where all vertices are able to reach other (being circular).

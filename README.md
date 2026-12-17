# dijkstra_kruskal_prim_simulator.c
Problem

A connected, undirected, weighted graph represents locations and their connection costs. For a given source and destination, find the shortest path (Dijkstra) and the path inside the Minimum Spanning Tree built by Kruskal and by Prim. Then remove one given edge and find all three again. Print Not Possible if a path or MST cannot be found.

Approach
Dijkstra: shortest path from source to destination.
Kruskal: sort the edges, pick them with Union-Find, then find the source to destination path in the MST using BFS.
Prim: grow the MST from vertex 0, then find the path using BFS.
Remove the given edge and run all three again.

Sample Output
Shortest Path: 0 -> 5 (Cost: 5)
Kruskal Path: 0 -> 2 -> 3 -> 5 (Cost: 6)
Prim Path:    0 -> 1 -> 3 -> 5 (Cost: 6)
After Removing Edge (3,5):
Updated Shortest Path: 0 -> 5 (Cost: 5)
Updated Kruskal Path:  0 -> 4 -> 5 (Cost: 9)
Updated Prim Path:     0 -> 4 -> 5 (Cost: 9)

#define INF 1000000000 // Define a constant for infinity

Path shortestPath(const Graph& g, int source, int dest) {
    int n = g.num_vertices();
    //edge cases:
    //invalid source or node
    if (source < 0 || source >= n || dest < 0 || dest >= n) {
        throw runtime_error("Invalid vertex");
    }
    //dest same as source
    if (source == dest) {
        vector<int> path;
        path.push_back(source);
        return Path(0, path);
    }

    vector<int> distTo(n, INF);
    distTo[source] = 0;

    // Initialize parent array to track the path
    vector<int> parent(n, -1);

    // Initialize visited array
    vector<bool> visited(n, false);

    // Use the Heap implementation from Assignment 4
    Heap<std::pair<int, int>> maxHeap;

    // (-dist, index of vertex)
    maxHeap.insert(std::make_pair(0, source));

    // Process vertices until heap is empty
    while (!maxHeap.empty()) {
        // Extract the vertex with min dist
        //std::pair is defined such that comporisons are always made
        //between the first parameter first and only the 2nd parameter if the first
        //parameter is the same
        std::pair<int, int> top = maxHeap.extractMax();
        int u = top.second; //taking the 2nd parameter of the pair, the index of "from" vertex
        if (visited[u]) continue;
        visited[u] = true;
        // stop at dest
        if (u == dest) break;

        // Process all neighbors of the current vertex
        for (const GraphEdge& edge : g.edges_from(u)) {
            int v = edge.dest(); //store int _dest in v;
            int weight = edge.weight(); //store int _weight in weight;

            // Relaxation step: if we found a shorter path to v through u
            if (distTo[u] + weight < distTo[v]) {
                // Update distance
                distTo[v] = distTo[u] + weight;
                // Update parent
                parent[v] = u;
                // When taking the negative of all values in a maxheap,
                // the extractmax function will extract the least negative value, 
                //i.e. the smallest absolute value
                maxHeap.insert(std::make_pair(-distTo[v], v));
            }
        }
    }

    // can't reach dest
    if (distTo[dest] == INF) {
        throw runtime_error("No path exists");
    }

    // build the path
    vector<int> path;
    for (int at = dest; at != -1; at = parent[at]) {
        path.push_back(at);
    }

    // Reverse path
    int left = 0;
    int right = path.size() - 1;
    while (left < right) {
        int temp = path[left];
        path[left] = path[right];
        path[right] = temp;
        left++;
        right--;
    }

    return Path(distTo[dest], path);
}
#include "graph.h"
#include "shortest_path.h"
#include "heap.cpp"
#define INF 1000000

class VertexDistance {
private:
	int _vertex;
	int _distance;

public:
	VertexDistance() : _vertex(-1), _distance(-1) {}
	VertexDistance(int vertex, int distance) : _vertex(vertex), _distance(distance) {}

	int vertex() const { return _vertex; }
	int distance() const { return _distance; }

	// For use with max-heap (negate distance to make it a min-heap)
	bool operator>(const VertexDistance& other) const {
		// Since we want a min-heap but have a max-heap, we invert the comparison
		return _distance < other._distance;
	}

	bool operator==(const VertexDistance& other) const {
		return _vertex == other._vertex;
	}
};

Path shortestPath(const Graph& g, int source, int dest) {
	int n = g.num_vertices();
	vector<int> distances(n, INF);
	distances[source] = 0; //shortest dist from source to source is zero
	Heap<VertexDistance> h1;
	h1.insert(VertexDistance(source, 0));
	vector<bool> visited(n, false);

	while (!(h1.empty())) {
		VertexDistance temp_min = h1.extractMax();  //extracts min, put into temp var
		int u = temp_min.vertex();
		if (visited[u]) continue; 
		visited[u] = true;
		if (u == dest) break;
		for (const GraphEdge& edge : g.edges_from(u)) {
			int v = edge.dest();
			int weight = edge.weight();
//relaxation
			if (!(visited[v]) && distances[u] != INF && distances[u] + weight < distances[v])


		}


	}


  return Path(0, vector<int>());
}
import heapq

def dijkstra(graph, start):
    distances = {node: float(inf) for node in graph}
    previous = {node: None for node in graph}
    distances[start]=0

    # priority queue
    pq = [(0, start)]

    while pq:
        current_distance, current_node = heapq.heappop(pq)

        if current_distance > distances[current_node]:
            continue

        for neighbor, weight in graph[current_node]:
            distance = current_distance + weight

            if distance < distances[neighbor]:
                distances[neighbor] = distance
                previous[neighbor] = current_node
                heapq.heappush(pq, (distance, neighbor))

    return distance, previous


def get_path(previous, target):
    path = []
    while target:
        path.append(target)
        target = previous[target]
    return path[::-1]

graph = {
    'A': [('B', 2), ('C', 1)],
    'B': [('D', 3)],
    'C': [('D', 4)],
    'D': []
}

distance , previous = dijkstra(graph, 'A')

print(distance)
print(get_path(previous, 'D'))
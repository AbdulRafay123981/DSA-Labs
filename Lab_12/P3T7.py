from collections import deque

maze = [
    "S..#.",
    ".##.#",
    "...#.",
    ".#..E",
]


def solve_maze(grid):
    rows, cols = len(grid), len(grid[0])
    start = end = None

    for r in range(rows):
        for c in range(cols):
            if grid[r][c] == 'S':
                start = (r, c)
            elif grid[r][c] == 'E':
                end = (r, c)

    queue = deque([start])
    parent = {start: None}

    while queue:
        r, c = queue.popleft()
        if (r, c) == end:
            break
        for dr, dc in [(-1, 0), (1, 0), (0, -1), (0, 1)]:
            nr, nc = r + dr, c + dc
            nxt = (nr, nc)
            if 0 <= nr < rows and 0 <= nc < cols:
                if grid[nr][nc] != '#' and nxt not in parent:
                    parent[nxt] = (r, c)
                    queue.append(nxt)

    if end not in parent:
        return None

    path = []
    cur = end
    while cur is not None:
        path.append(cur)
        cur = parent[cur]
    path.reverse()
    return path


def print_maze_with_path(grid, path):
    path_set = set(path)
    for r, row in enumerate(grid):
        line = []
        for c, ch in enumerate(row):
            if (r, c) in path_set and ch not in ('S', 'E'):
                line.append('*')
            else:
                line.append(ch)
        print(''.join(line))


path = solve_maze(maze)
if path is None:
    print("No path")
else:
    print("Minimum steps:", len(path) - 1)
    print_maze_with_path(maze, path)

# Test with exit closed
blocked = [row.replace('E', '#') for row in maze]
print("Blocked test:", "No path" if solve_maze(blocked) is None else "Path found")
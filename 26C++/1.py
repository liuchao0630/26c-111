import os
import time
import random

# 游戏配置
WIDTH = 40   # 地图宽度
HEIGHT = 20  # 地图高度
ALIVE = "■"  # 活细胞符号
DEAD = " "   # 死细胞符号

def create_grid():
    """创建一个随机初始化的网格"""
    return [[random.choice([ALIVE, DEAD]) for _ in range(WIDTH)] for _ in range(HEIGHT)]

def print_grid(grid):
    """在终端打印网格"""
    os.system('cls' if os.name == 'nt' else 'clear') # 清屏
    for row in grid:
        print("".join(row))

def get_neighbors(grid, r, c):
    """计算某个细胞周围的活细胞数量"""
    count = 0
    for i in range(-1, 2):
        for j in range(-1, 2):
            if i == 0 and j == 0:
                continue
            nr, nc = r + i, c + j
            if 0 <= nr < HEIGHT and 0 <= nc < WIDTH and grid[nr][nc] == ALIVE:
                count += 1
    return count

def update(grid):
    """根据生命游戏规则更新网格"""
    new_grid = [[DEAD for _ in range(WIDTH)] for _ in range(HEIGHT)]
    for r in range(HEIGHT):
        for c in range(WIDTH):
            neighbors = get_neighbors(grid, r, c)
            
            # 规则 1: 如果活细胞周围有2个或3个活细胞，该细胞继续存活
            if grid[r][c] == ALIVE and neighbors in [2, 3]:
                new_grid[r][c] = ALIVE
            # 规则 2: 如果死细胞周围正好有3个活细胞，该细胞变成活细胞
            elif grid[r][c] == DEAD and neighbors == 3:
                new_grid[r][c] = ALIVE
            # 规则 3: 其他情况细胞死亡或保持死亡
    return new_grid

def main():
    grid = create_grid()
    try:
        while True:
            print_grid(grid)
            grid = update(grid)
            time.sleep(0.2) # 刷新间隔
    except KeyboardInterrupt:
        print("\n游戏结束")

if __name__ == "__main__":
    main()
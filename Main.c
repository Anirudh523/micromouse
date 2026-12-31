#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "API.h"
#define shift(x) (1U << (x))
#define MAX_INTEGER (2147483647)
#define MAZE_LENGTH (16)
#define GRID_SIZE (256)

static const int d_x[4] = { -1,  0, 1, 0 };
static const int d_y[4] = {  0, -1, 0, 1 };

typedef struct {
    int x;
    int y;
} Coord;

typedef enum {
    WEST = 0,
    SOUTH = 1,
    EAST = 2,
    NORTH = 3
} Direction;

typedef struct {
    Coord pos;
    Direction dir;
    bool blocked;
} Cell;

typedef struct {
    Cell cells[16][16];
    int distances[16][16];
    int walls[16][16];
    Coord mouse_Pos;
    Coord goal_Pos;
    Direction mouse_direction;
} Maze;

void debugLog(char* text) {
    fprintf(stderr, "%s\n", text);
    fflush(stderr);
}

void setInitialDistances(Maze* maze){
    for(int i = 0; i < 16; i++){
        for(int j = 0; j < 16; j++){
            maze->distances[i][j] = MAX_INTEGER;
        }
    }
}

void getNeighbors(Coord* pos, Maze* maze, Cell cells[4]){
    for(int i = 0; i < 4; ++i){
        Coord new_pos;
        new_pos.x = pos->x + d_x[i];
        new_pos.y = pos->y + d_y[i];
        Cell c;
        c.pos = new_pos;
        c.dir = (Direction)i;
        if(new_pos. x < 0 || new_pos.x >= 16){
            c.blocked = true;
        } else if(new_pos.y < 0 || new_pos.y >= 16){
            c.blocked = true;
        } else if(maze->walls[pos->y][pos->x] & shift(i)){
            c.blocked = true;
        } else {
            c.blocked = false;
        }
        cells[i] = c;
    }
}

Direction getBestCell(Coord* pos, Maze* maze){
    Cell neighbors[4];
    getNeighbors(pos, maze, neighbors);
    int min_distance = MAX_INTEGER;
    Direction best_neighbor = WEST;
    for(int i = 0; i < 4; ++i){
        Cell neighbor = neighbors[i];
        if(!neighbor.blocked){
            Coord new_pos = neighbor.pos;
            int distance = maze->distances[new_pos.y][new_pos.x];
            if(distance < min_distance){
                best_neighbor = neighbor.dir;
                min_distance = distance;
            }
        }
    }
    return best_neighbor;
}

Direction clockwiseStep(Direction dir) {
    return (Direction)((dir + 3) % 4);
}

Direction counterClockwiseStep(Direction dir) {
    return (Direction)((dir + 1) % 4);
}

void turn_left(Maze* maze){
    maze->mouse_direction = counterClockwiseStep(maze->mouse_direction);
    API_turnLeft();
}

void turn_right(Maze* maze){
    maze->mouse_direction = clockwiseStep(maze->mouse_direction);
    API_turnRight();
}

void setgoalCell(Maze* maze, Coord c){
    maze->distances[c.y][c.x] = 0;
    maze->goal_Pos = c;
}

void update_direction(Maze* maze){
    Direction new_direction = getBestCell(&maze->mouse_Pos, maze);

    int diff = (new_direction - maze->mouse_direction + 4) % 4;

    if (diff == 1) {
        turn_left(maze);
    } else if (diff == 2) {
        turn_right(maze);
        turn_right(maze);
    } else if (diff == 3) {
        turn_right(maze);
    }
}

void move_mouse(Maze* maze, Direction dir){
    if(!API_moveForward()){
        debugLog("Move failed");
        return;
    }
    if(dir == WEST){
        maze->mouse_Pos.x = maze->mouse_Pos.x - 1;
    } else if(dir == SOUTH){
        maze->mouse_Pos.y = maze->mouse_Pos.y - 1;
    } else if(dir == EAST){
        maze->mouse_Pos.x = maze->mouse_Pos.x + 1;
    } else {
        maze->mouse_Pos.y = maze->mouse_Pos.y + 1;
    }
}

void add_walls(Maze* maze, int x, int y, Direction dir){
    maze->walls[y][x] |= shift(dir);
    int n_x = x + d_x[dir];
    int n_y = y + d_y[dir];
    if(n_x >= 0 && n_y >= 0 && n_x < MAZE_LENGTH && n_y < MAZE_LENGTH){
        int new_dir = (dir + 2)% 4;
        maze->walls[n_y][n_x] |=  shift(new_dir);
    }
}

void updateWalls(Maze* maze){
    Direction curr_dir = maze->mouse_direction;
    Coord pos = maze -> mouse_Pos;
    if(API_wallFront()){
        add_walls(maze, pos.x, pos.y, curr_dir);
    }
    if(API_wallLeft()){
        add_walls(maze, pos.x, pos.y, (curr_dir+1)%4);
    }
    if(API_wallRight()){
        add_walls(maze, pos.x, pos.y, (curr_dir+3)%4);
    }
}

void updateSimulator(Maze m){
    for(int i = 0; i < MAZE_LENGTH; ++i){
        for(int j = 0; j < MAZE_LENGTH; ++j){
            if(m.walls[i][j] & shift(WEST)){
                API_setWall(j,i, 'w');
            }
            if(m.walls[i][j] & shift(SOUTH)){
                API_setWall(j, i, 's');
            }
            if(m.walls[i][j] & shift(EAST)){
                API_setWall(j, i, 'e');
            }
            if(m.walls[i][j] & shift(NORTH)){
                API_setWall(j, i, 'n');
            }
        }
    }
}


void floodfill(Maze* maze){
    int front = 0;
    int back = 0;
    Coord queue[GRID_SIZE];
    setInitialDistances(maze);
    for(int i = 7; i <= 8; ++i){
        for(int j = 7; j <= 8; ++j){
            maze->distances[i][j] = 0;
            queue[back++] = (Coord){j, i};
        }
    }
    while(front < back){
        Coord current_elem = queue[front++];
        int cost = maze->distances[current_elem.y][current_elem.x];
        Cell neighbors[4];
        getNeighbors(&current_elem, maze, neighbors);
        for(int i = 0; i < 4; ++i){
            Cell ce = neighbors[i];
            Coord c = ce.pos;
            if(!ce.blocked && (cost+1 < maze->distances[c.y][c.x])){
                maze->distances[c.y][c.x] = cost + 1;
                queue[back++] = c;
            }
        }
    }
}

int main(void) {
    debugLog("Running...");
    API_setColor(0, 0, 'G');
    API_setText(0, 0, "abc");
    Maze m = {0};
    m.mouse_direction = NORTH;
    m.mouse_Pos = (Coord){0, 0};
    m.goal_Pos = (Coord){8, 8};
    setInitialDistances(&m);
    while (m.distances[m.mouse_Pos.y][m.mouse_Pos.x] != 0) {
        updateWalls(&m);
        floodfill(&m);
        updateSimulator(m);
        update_direction(&m);
        move_mouse(&m, m.mouse_direction);
    }
    debugLog("Reached the center");
    return 0;
}
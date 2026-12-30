#include <stdio.h>
#include <stdlib.h>
#include "API.h"
#define shift(x) (1U << (x))
constant int GRID_SIZE = 256

struct Coord {
    int x;
    int y;
};

enum Direction {
    NORTH = 0,
    WEST = 1,
    SOUTH = 2,
    EAST = 3
};

struct Cell {
    Coord pos;
    Direction dir;
    bool blocked;
};



struct Maze {
    Cell cells[16][16];
    int distances[16][16];
    int walls[16][16];
};

void simulateMaze(Maze* maze){
    for(int i = 0; i < 16; i++){
        for(int j = 0; j < 16; j++){
            maze->distances[i][j] = 2147483647;
        }
    }
}

void changeCell(){

}

Cell* getNeighbors(Coord* pos, Maze* maze){
    int d_x = [0, -1, 0, 1];
    int d_y = [-1, 0, 1, 0];
    int** w = maze -> walls;
    Cell cells[4];
    for(int i = 0; i < 4; ++i){
        Coord new_pos;
        new_pos.x = pos.x + d_x[i];
        new_pos.y = pos.y + d_y[i];
        Cell c;
        c.pos = new_pos;
        c.dir = i;
        if(new_pos. x < 0 || new_pos.x >= 16){
            c.blocked = true;
        } else if(new_pos.y < 0 || new_pos.y >= 16){
            c.blocked = true;
        } else if(w[pos.x][pos.y] & shift(i)){
            c.blocked = true;
        } else {
            c.blocked = false;
        }
        cells[i] = c;
    }
    return cells;
}

Cell getBestCell(Coord* pos){

}

Direction clockwiseStep(){

}

Direction counterClockwiseStep(){

}

void setgoalCell(){

}

void move(){

}

void updateSimulator(){

}


void floodfill(Maze* maze, Coord start, int walls[16][16]){
    int** d = maze->distances;
    int front = 0;
    int back = 0;
    Coord* queue[16*16];
    queue[back++] = start;
    d[start.x][start.y] = 0;
    while(front < back){
        Coord* current_elem = queue[(front++ % 256)];
        int cost = d[current_elem.y][current_elem.x]
        Cell* neighbors = getNeighbors(current_elem, maze);
        for(int i = 0; i < neighbors.length; ++i){
            Cell ce = neighbors[i];
            Coord c = ce.pos;
            if(!c.blocked && (cost+1 < d[c.y][c.x])){
                d[c.y][c.x] = cost + 1;
                queue[(back++ % 256)] = c;
            }
        }
    }
}



void log(char* text) {
    fprintf(stderr, "%s\n", text);
    fflush(stderr);
}

int main(int argc, char* argv[]) {
    log("Running...");
    API_setColor(0, 0, 'G');
    API_setText(0, 0, "abc");
    while (1) {
        if (!API_wallLeft()) {
            API_turnLeft();
        }
        while (API_wallFront()) {
            API_turnRight();
        }
        API_moveForward();
    }
}

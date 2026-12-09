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

Coord[] getNeighbors(Maze* m, int* walls){
    int[] dr = {0,0,1,-1};
    int[] dc = {1,-1,0,0};
    Coord[]
    for(int i = 0; i < 4; ++i){
        if(m.x )
    }

}


void floodfill(Maze* maze, Coord start, int walls[16][16]){
    maze->distances[start.pos.y][start.pos.x] = 0;
    int front = 0;
    int back = 0;
    Coord queue[16*16];
    queue[back++] = start;
    bool visited[16][16] = {false};
    while(front < back){
        Coord current_elem = queue[front++];
        Cell[] neighbors = getNeighbors(current_elem, walls);
        for(int i = 0; i < neighbors.length; ++i){
            Coord c = neighbors[i].pos;
            if(!visited[c.y][c.x] && !neighbors[i].blocked){
                maze->distances[c.y][c.x] = maze->distances[current_elem.y][current_elem.x] + 1;
                queue[back++] = neighbors[i];
                visited[c.y][c.x] = true;
            }
        }
        back = back % GRID_SIZE;
        front = front % GRID_SIZE;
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

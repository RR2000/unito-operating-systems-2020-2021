#ifndef MAP_H
#define MAP_H

#define SO_WIDTH 20
#define SO_HEIGTH 10

struct s_cell{
    int x;
    int y;
    int capacity;
    int source;
    int sem_num;
    long crossing_time;
};

struct s_map{
    int SO_SOURCES;
    int SO_HOLES;
    long SO_TIMENSEC_MIN;
    long SO_TIMENSEC_MAX;
    int SO_CAP_MIN;
    int SO_CAP_MAX;
    struct s_cell cells[SO_WIDTH][SO_HEIGTH];
};

void genValidPosition(struct s_map map, int *x, int *y);
void populateMap(struct s_map*);
void printMap(struct s_map);
struct s_cell nextCell(struct s_map, int, int, int, int);

#endif /*MAP_H_*/

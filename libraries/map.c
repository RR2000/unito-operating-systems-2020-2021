#include "map.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

/*Genera posizione valida (no buco)*/
void genValidPosition(struct s_map map, int *x, int *y){
    do{
        *x = rand()%SO_WIDTH;
        *y = rand()%SO_HEIGTH;
    }while(map.cells[*x][*y].capacity == -1);
}

/*Controlla se la cella presa in considerazione ha le 8 celle adiacenti libere*/
int hasNeighbors(struct s_cell map[SO_WIDTH][SO_HEIGTH], int x, int y){
    int res = 0;
    
    if(x-1 >= 0 && y+1 < SO_HEIGTH){
        if(map[x-1][y+1].capacity == -1)
            return 1;
    }
    if(y+1 < SO_HEIGTH){
        if(map[x][y+1].capacity == -1)
            return 1;
    }
    if(x+1 < SO_WIDTH && y+1 < SO_HEIGTH){
        if(map[x+1][y+1].capacity == -1)
            return 1;
    }
    if(x-1 >= 0){
        if(map[x-1][y].capacity == -1)
            return 1;
    }
    if(x+1 < SO_WIDTH){
        if(map[x+1][y].capacity == -1)
            return 1;
    }
    if(x-1 >= 0 && y-1 >= 0){
        if(map[x-1][y-1].capacity == -1)
            return 1;
    }
    if(y-1 >= 0){
        if(map[x][y-1].capacity == -1)
            return 1;
    }
    if(x+1 < SO_WIDTH && y-1 >= 0){
        if(map[x+1][y-1].capacity == -1)
            return 1;
    }
    
    
    return 0;
}
/*Definisce la mappa con tutte le sue specifiche*/
void populateMap(struct s_map *map){

    int placed_holes = 0, placed_sources = 0;
    int max_try_holes = map->SO_HOLES*100, max_try_sources = map->SO_SOURCES*100;
    int x, y;
    int sem_num = 0;
    srand(getpid());
    
    /*svuoto la mappa e aggiungo info coordinate*/
    for(x = 0; x < SO_WIDTH; x++){
        for(y = 0; y < SO_HEIGTH; y++){
            map->cells[x][y].source = 0;
            map->cells[x][y].capacity = 0;
            map->cells[x][y].x = x;
            map->cells[x][y].y = y;
        }
    }
    
    /*piazzo i buchi*/
    while(placed_holes < map->SO_HOLES && max_try_holes > 0){
        int x = rand()%SO_WIDTH;
        int y = rand()%SO_HEIGTH;
        /*se non ha vicini e non è già un buco*/
        if(!hasNeighbors(map->cells, x, y) && map->cells[x][y].capacity != -1){
            map->cells[x][y].capacity = -1;
            placed_holes++;
        }else{
            max_try_holes--;
            if(max_try_holes == 0)
                printf("Inseriti solo %d buchi: tentativi finiti.\n", placed_holes);
        }
    }
    
    /*piazzo sorgenti*/
    while(placed_sources < map->SO_SOURCES && max_try_sources > 0){
        int x, y;
        genValidPosition(*map, &x, &y);
        
        if(map->cells[x][y].source == 0 && map->cells[x][y].capacity != -1){
            map->cells[x][y].source = 1;
            placed_sources++;
        }else{
            max_try_sources--;
            if(max_try_sources == 0){
                printf("Piazzate %d sorgenti anziche' %d, verranno inserite in modo non randomico\n", placed_sources, map->SO_SOURCES);
            }
        }
    }
    
    /*definisco capacita, tempo ed il numero del semaforo*/
    /*inserisco anche sorgenti rimanenti, nel caso in cui ci siano*/
    /*Il programma non controlla se il numero di sorgenti da inserire è maggiore del numero di posti disponibili*/
    for(x = 0; x < SO_WIDTH; x++){
        for(y = 0; y < SO_HEIGTH; y++){
            if(map->cells[x][y].capacity == 0){ /*capacita, tempo, numero semaforo*/
                map->cells[x][y].capacity = map->SO_CAP_MIN + rand()%(map->SO_CAP_MAX - map->SO_CAP_MIN + 1);
                map->cells[x][y].crossing_time = map->SO_TIMENSEC_MIN + rand()%(map->SO_TIMENSEC_MAX - map->SO_TIMENSEC_MIN + 1);
                map->cells[x][y].sem_num = sem_num;
                sem_num++;
            }
            if(placed_sources < map->SO_SOURCES && map->cells[x][y].capacity != -1 && map->cells[x][y].source == 0){/*sorgenti rimanenti*/
                map->cells[x][y].source = 1;
                placed_sources++;
            }
        }
    }
    
}
/*Stampa graficamente la mappa*/
void printMap(struct s_map map){
    int x, y;
    
    for(x = 0; x < SO_WIDTH; x++){
        for(y = 0; y < SO_HEIGTH; y++){
            printf("|");
            if(map.cells[x][y].capacity == -1)
                printf("#########");
            else{
                if(map.cells[x][y].sem_num < 10)
                    printf("0");
                if(map.cells[x][y].sem_num < 100)
                    printf("0");
                printf("%d-", map.cells[x][y].sem_num); 
                if(map.cells[x][y].capacity < 10)
                    printf("0");
                if(map.cells[x][y].capacity < 100)
                    printf("0");
                printf("%d-", map.cells[x][y].capacity);
                printf("%d", map.cells[x][y].source);
            }
        }
        printf("|\n");
    }
}

struct s_cell nextCell(struct s_map map, int curr_x, int curr_y, int dest_x, int dest_y){
    struct s_cell next;
    
    int success = 0;
    int test = 0;
    int dir_x = 0, dir_y = 0;
    
    if(curr_x == dest_x && curr_y == dest_y){ /*giusto per sicurezza*/
        next = map.cells[curr_x][curr_y];
        printf("Questo non sarebbo dovuto succedere!\n");
    } else {
        while(success == 0){
            if(success == 0 && rand()%2 == 0 && (dest_x - curr_x) > 0 || (dest_x - curr_x) < 0){ /*muovo la x*/
                if(curr_x + 1 < SO_WIDTH && (dest_x - curr_x) > 0 && map.cells[curr_x + 1][curr_y].capacity != -1){ /*devo andare a destra e non c'è un palazzo*/
                    success = 1;
                    curr_x++;
                } else if(curr_x - 1 >= 0 && (dest_x - curr_x) < 0 && map.cells[curr_x - 1][curr_y].capacity != -1){ /*devo andare a sinistra e non c'è un palazzo*/
                    success = 1;
                    curr_x--;
                } else if(test > 2){
                    if(rand()%2 == 0){
                        if(curr_y - 1 >= 0 && map.cells[curr_x][curr_y - 1].capacity != -1){ 
                            success = 1;
                            curr_y--;
                        }else if(curr_y + 1 < SO_HEIGTH && map.cells[curr_x][curr_y + 1].capacity != -1){
                            success = 1;
                            curr_y++;
                        }
                    } else{
                        if(curr_y + 1 < SO_HEIGTH && map.cells[curr_x][curr_y + 1].capacity != -1){
                            success = 1;
                            curr_y++;
                        }else if(curr_y - 1 >= 0 && map.cells[curr_x][curr_y - 1].capacity != -1){
                            success = 1;
                            curr_y--;
                        }
                    }
                }
            }else if(success == 0 && (dest_y - curr_y) > 0 || (dest_y - curr_y) < 0){ /*muovo la y*/
                if(curr_y + 1 < SO_HEIGTH && (dest_y - curr_y) > 0 && map.cells[curr_x][curr_y + 1].capacity != -1){ /*devo andare giù se non c'è un palazzo*/
                    success = 1;
                    curr_y++;
                } else if(curr_y - 1 >= 0 && (dest_y - curr_y) < 0 && map.cells[curr_x][curr_y - 1].capacity != -1){ /*devo andare su se non c'è un palazzo*/
                    success = 1;
                    curr_y--;
                } else if(test > 2){ 
                    if(rand()%2 == 0){
                        if(curr_x - 1 >= 0 && map.cells[curr_x - 1][curr_y].capacity != -1){
                            success = 1;
                            curr_x--;
                        } else if(curr_x + 1 < SO_WIDTH && map.cells[curr_x + 1][curr_y].capacity != -1){
                            success = 1;
                            curr_x++;
                        }
                    }else{
                        if(curr_x + 1 < SO_WIDTH && map.cells[curr_x + 1][curr_y].capacity != -1){
                            success = 1;
                            curr_x++;
                        }else if(curr_x - 1 >= 0 && map.cells[curr_x - 1][curr_y].capacity != -1){
                            success = 1;
                            curr_x--;
                        } 
                    }
                }
            }
            
            test++;
            if(test > 10){
                next.x = -1;
                next.y = -1;
                success = 1;
            }
        }
    }
    
    if(test <= 10)
        next = map.cells[curr_x][curr_y];
    
    if(next.capacity == -1)
        printf("SEI FINITO IN UN PALAZZO!\n");
    
    return next;
}






























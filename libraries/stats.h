#ifndef STATS_H
#define STATS_H

#include "map.h"

#define SSUCCESS 0 /*successo*/         /*int*/
#define SIGNORED 1 /*inevasi*/          /*int*/
#define SABORTED 2 /*abiortiti*/        /*int*/
#define SSOURCES 3 /*SO_SOURCES*/       /*point o prendo map*/
#define STOPCELS 4 /*SO_TOP_CELLS*/     /*point o prendo map*/
#define STAXCELS 5 /*numero di celle*/  /*s_stat_taxi*/
#define STAXTIME 6 /*tempo*/            /*s_stat_taxi*/
#define STAXREQS 7 /*numero richieste*/ /*s_stat_taxi*/

struct s_stat_taxi{
    int taxi;
    int travelled_cells;
    long time;
    int num_reqs;
};

/*quando incremento incremento sia il now che il total ma quando decremento lo faccio solo con il now*/
struct s_stat_cell{
    int x;
    int y;
    int num_taxi_now;   /*inc e dec*/
    int num_taxi_total; /*inc*/
    int num_source_used;/*inc*/
};

union u_stats{
    int value;
    struct s_stat_taxi stat_taxi;
    struct s_stat_cell** stat_map;
};

void initStat();

void incStat(int statType);
void maxStat(int statType, int value, int taxi_num);

void incStatMap(int statType, int x, int y);
void decStatMap(int statType, int x, int y);

struct s_stat_cell *topCellsByTaxi(int arraySize);
struct s_stat_cell *topCellsBySource(int arraySize);

int readStatInt(int statType);
void readStatTaxi(int statType, struct s_stat_taxi *taxi);
void readStatMap(int statType, struct s_stat_cell statReturn[SO_WIDTH][SO_HEIGTH]);

int destroyStats();


#endif /*SEMAPHORE_H*/

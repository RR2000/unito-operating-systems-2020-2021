#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/sem.h>
#include <sys/errno.h>
#include <string.h>
#include "stats.h"
#include "map.h"

#define KEY 0x05102204

union semun{
    int val;
    struct semid_sd* buf;
    unsigned short* array;
    struct seminfo* __buf;
};

void initSemStat(){ /*imposta al semaforo num una massima disponibilita' di max*/

    union semun arg;
    int id, res, i;
    int num_stats = 8;
    
    id = semget(KEY, num_stats, 0666 | IPC_CREAT);
    if(id == -1){
        printf("\nErrore fatale durante initSemStat(), semget(%X, %d, 0666 | IPC_CREAT), errno = %s\n",KEY, num_stats, strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    for(i = 0; i < num_stats; i++){
        arg.val = 1;
        
        if(semctl(id, i, SETVAL, arg) == -1){
            printf("\nErrore fatale durante initSemStat(), semctl(%d, %d, SETVAL, arg.val = 1), errno = %s\n", id, i, strerror(errno));
            exit(EXIT_FAILURE);
        }
    }
}

void relSemStat(int statType){
    struct sembuf sops;
    int res;
    int id = semget(KEY, 8, 0666);
    if(id == -1){
        printf("\nErrore fatale durante relSemStat(), semget(%X, 8, 0666), errno = %s\n", KEY, strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    sops.sem_num = statType;
    sops.sem_op = +1;
    sops.sem_flg = 0;
    
    if(semop(id, &sops, 1) == -1){
        printf("\nErrore fatale durante relSemStat(), semop(%d, &sops, 1), errno = %s\n", id, strerror(errno));
        exit(EXIT_FAILURE);
    }
}

void resSemStat(int statType){
    struct sembuf sops;
    int res;
    int id;
    
    id = semget(KEY, 8, 0666);
    if(id == -1){
        printf("\nErrore fatale durante resSemStat(), semget(%X, 8, 0666), errno = %s\n", KEY, strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    sops.sem_num = statType;
    sops.sem_op = -1;
    sops.sem_flg = 0;
    
    if(semop(id, &sops, 1) == -1 && errno != 4){
        printf("\nErrore fatale durante resSemStat(), semop(%d, &sops, 1), errno = %s\n", id, strerror(errno));
        exit(EXIT_FAILURE);
    }else if(errno == 4){
        relSemStat(statType);
    }
}

void desSemStat(){
    int id;
    id = semget(KEY, 8, 0666);
    
    if(id == -1){
        printf("\nErrore fatale durante desSemStat(), semget(%X, 8, 0666), errno = %s\n", KEY, strerror(errno));
        exit(EXIT_FAILURE);
    }
        
    if(semctl(id, 0, IPC_RMID) == -1){
        printf("\nErrore fatale durante desSemStat(), semctl(%d, 0, IPC_RMID), errno = %s\n", id, strerror(errno));
        exit(EXIT_FAILURE);
    }
    
}
/*FINE PARTE SEMAFORI*/

/*INIZIO PARTE STATISTICHE*/


void writeStat(int statType, union u_stats stats){
    
    key_t key = ftok("./", statType);
    
    resSemStat(statType);
    
    if(statType == SSUCCESS || statType == SIGNORED || statType == SABORTED){
        int id;
        int *statPointer;
        
        id = shmget(key, sizeof(int), 0666 | IPC_CREAT);
        if(id == -1){
            printf("\nErrore fatale durante writeStat(), id = -1, errno = %s\n", strerror(errno));
            exit(EXIT_FAILURE);
        }
    
        statPointer = (int *) shmat(id ,NULL, 0);
        if(statPointer == (void*)-1){
            printf("\nErrore fatale durante writeStat(), shmat(%d ,NULL, 0), errno = %s\n", id, strerror(errno));
            exit(EXIT_FAILURE);
        }
        
        *statPointer = stats.value;
    }else if(statType == SSOURCES || statType == STOPCELS){
        int id = shmget(key, sizeof(stats.stat_map) * sizeof(stats.stat_map[0]), 0666 | IPC_CREAT);
        
        struct s_stat_cell ***statPointer = (struct s_stat_cell ***) shmat(id ,NULL, 0);
        *statPointer = stats.stat_map;
        
    }else if(statType == STAXCELS || statType == STAXTIME || statType == STAXREQS){
        int id = shmget(key, sizeof(struct s_stat_taxi), 0666 | IPC_CREAT);
        
        struct s_stat_taxi *statPointer = (struct s_stat_taxi *) shmat(id ,NULL, 0);
        *statPointer = stats.stat_taxi;
    }else{
        printf("\nErrore fatale durante writeStat(%d): non puoi usare questa funzione con questo tipo\n", statType);
        exit(EXIT_FAILURE);
    }
    
    relSemStat(statType);
}


void initStat(){
    int i, j, c, id;
    union u_stats num_zero, taxi_default;/*, map_default;*/
    struct s_stat_cell ***map_default;
    key_t key;
    
    c = 0;
    key = ftok("./", SSOURCES);
    id = shmget(key, sizeof(struct s_stat_cell**) * SO_WIDTH, 0666 | IPC_CREAT);
    if(id == -1){
        printf("\nErrore fatale durante initStat(), shmget(ftok(), size, 0666), errno = %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    map_default = shmat(id ,NULL, 0);
    if(map_default == (void*)-1){
        printf("\nErrore fatale durante initStat(), shmat(%d, NULL, 0), errno = %s\n", id, strerror(errno));
        exit(EXIT_FAILURE);
    }
    for(i = 0; i < SO_WIDTH; i++){
        id = shmget(ftok("./libraries/map.c", c), sizeof(struct s_stat_cell*) * SO_HEIGTH, 0666 | IPC_CREAT);
        if(id == -1){
            printf("\nErrore fatale durante initStat(), shmget(ftok(), size, 0666), errno = %s\n", strerror(errno));
            exit(EXIT_FAILURE);
        }
        map_default[i] = shmat(id ,NULL, 0);
        if(map_default[i] == (void*)-1){
            printf("\nErrore fatale durante initStat(), shmat(%d, NULL, 0), errno = %s\n", id, strerror(errno));
            exit(EXIT_FAILURE);
        }
        c++;
        for(j = 0; j < SO_HEIGTH; j++){
            id = shmget(ftok("./libraries/map.c", c), sizeof(struct s_stat_cell), 0666 | IPC_CREAT);
            if(id == -1){
                printf("\nErrore fatale durante initStat(), shmget(ftok(), size, 0666), errno = %s\n", strerror(errno));
                exit(EXIT_FAILURE);
            }
            map_default[i][j] = shmat(id ,NULL, 0);
            if(map_default[i][j] == (void*)-1){
                printf("\nErrore fatale durante initStat(), shmat(%d, NULL, 0), errno = %s\n", id, strerror(errno));
                exit(EXIT_FAILURE);
            }
            map_default[i][j]->x = i;
            map_default[i][j]->y = j;
            map_default[i][j]->num_taxi_now = 1565165;
            map_default[i][j]->num_taxi_total = 0;
            map_default[i][j]->num_source_used = 0;
            c++;
        }
    }
    
    c = 0;
    key = ftok("./", STOPCELS);
    id = shmget(key, sizeof(struct s_stat_cell**) * SO_WIDTH, 0666 | IPC_CREAT);
    if(id == -1){
        printf("\nErrore fatale durante initStat(), shmget(ftok(), size, 0666), errno = %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    map_default = shmat(id ,NULL, 0);
    if(map_default == (void*)-1){
        printf("\nErrore fatale durante initStat(), shmat(%d, NULL, 0), errno = %s\n", id, strerror(errno));
        exit(EXIT_FAILURE);
    }
    for(i = 0; i < SO_WIDTH; i++){
        id = shmget(ftok("./libraries/stats.c",c), sizeof(struct s_stat_cell*) * SO_HEIGTH, 0666 | IPC_CREAT);
        if(id == -1){
            printf("\nErrore fatale durante initStat(), shmget(ftok(), size, 0666), errno = %s\n", strerror(errno));
            exit(EXIT_FAILURE);
        }
        map_default[i] = shmat(id ,NULL, 0);
        if(map_default[i] == (void*)-1){
            printf("\nErrore fatale durante initStat(), shmat(%d, NULL, 0), errno = %s\n", id, strerror(errno));
            exit(EXIT_FAILURE);
        }
        c++;
        for(j = 0; j < SO_HEIGTH; j++){
            id = shmget(ftok("./libraries/stats.c",c), sizeof(struct s_stat_cell), 0666 | IPC_CREAT);
            if(id == -1){
                printf("\nErrore fatale durante initStat(), shmget(ftok(), size, 0666), errno = %s\n", strerror(errno));
                exit(EXIT_FAILURE);
            }
            map_default[i][j] = shmat(id ,NULL, 0);
            if(map_default[i][j] == (void*)-1){
                printf("\nErrore fatale durante initStat(), shmat(%d, NULL, 0), errno = %s\n", id, strerror(errno));
                exit(EXIT_FAILURE);
            }
            map_default[i][j]->x = i;
            map_default[i][j]->y = j;
            map_default[i][j]->num_taxi_now = 0;
            map_default[i][j]->num_taxi_total = 0;
            map_default[i][j]->num_source_used = 0;
            c++;
        }
    }
    
    num_zero.value = 0;
    
    taxi_default.stat_taxi.taxi = -1;
    taxi_default.stat_taxi.travelled_cells = -1;
    taxi_default.stat_taxi.time = -1;
    taxi_default.stat_taxi.num_reqs = -1;
    
    initSemStat();
    
    writeStat(SSUCCESS, num_zero);
    writeStat(SIGNORED, num_zero);
    writeStat(SABORTED, num_zero);
    
    
    writeStat(STAXCELS, taxi_default);
    writeStat(STAXTIME, taxi_default);
    writeStat(STAXREQS, taxi_default);
    
    fflush(stdout);
}

void incStat(int statType){

    key_t key = ftok("./", statType);
    
    resSemStat(statType);
    
    if(statType == SSUCCESS || statType == SIGNORED || statType == SABORTED){
        int id = shmget(key, sizeof(int), 0666 | IPC_CREAT);
    
        int *statPointer = (int *) shmat(id ,NULL, 0);
        *statPointer += 1;
    }else{
        printf("\nErrore fatale durante incStat(%d): non puoi usare questa funzione con questo tipo\n", statType);
        exit(EXIT_FAILURE);
    }
    
    relSemStat(statType);
}

void incStatMap(int statType, int x, int y){
    key_t key = ftok("./", statType);
    struct s_stat_cell*** statPointer;
    if(statType == STOPCELS){
        int id = shmget(key, 0, 0666 | IPC_CREAT);
        statPointer = shmat(id ,NULL, 0);
        resSemStat(statType);
        statPointer[x][y]->num_taxi_now++;
        statPointer[x][y]->num_taxi_total++;
        relSemStat(statType);
    }else if(statType == SSOURCES){
        int id = shmget(key, 0, 0666 | IPC_CREAT);
        statPointer = shmat(id ,NULL, 0);
        resSemStat(statType);
        statPointer[x][y]->num_source_used++;
        relSemStat(statType);
    }else{
        printf("\nErrore fatale durante incStatMap(%d): non puoi usare questa funzione con questo tipo\n", statType);
        exit(EXIT_FAILURE);
    }
    
}

void decStatMap(int statType, int x, int y){

    key_t key = ftok("./", statType);
    struct s_stat_cell*** statPointer;
    
    if(statType == STOPCELS){
        int id = shmget(key, 0, 0666 | IPC_CREAT);
        statPointer = shmat(id ,NULL, 0);
        resSemStat(statType);
        statPointer[x][y]->num_taxi_now--;
        relSemStat(statType);
    }else{
        printf("\nErrore fatale durante decStatMap(%d): non puoi usare questa funzione con questo tipo\n", statType);
        exit(EXIT_FAILURE);
    }
}

void maxStat(int statType, int value, int taxi_num){

    key_t key = ftok("./", statType);
    
    resSemStat(statType);
    
    if(statType == STAXCELS || statType == STAXTIME || statType == STAXREQS){
        int id = shmget(key, sizeof(struct s_stat_taxi), 0666 | IPC_CREAT);
    
        struct s_stat_taxi *statPointer = (struct s_stat_taxi *) shmat(id ,NULL, 0);
        
        if(statType == STAXCELS && value > statPointer->travelled_cells){
            statPointer->travelled_cells = value;
            statPointer->taxi = taxi_num;
        }else if(statType == STAXTIME && value > statPointer->time){
            statPointer->time = value;
            statPointer->taxi = taxi_num;
        }else if(statType == STAXREQS && value > statPointer->num_reqs){
            statPointer->num_reqs = value;
            statPointer->taxi = taxi_num;
        }
        
    }else{
        printf("\nErrore fatale durante maxStat(%d): non puoi usare questa funzione con questo tipo\n", statType);
        exit(EXIT_FAILURE);
    }
    
    relSemStat(statType);
}

int containsCell(struct s_stat_cell cells[], int size, int x, int y){
    int i, res = 0;
    
    for(i = 0; i < size; i++){
        if(cells[i].x == x && cells[i].y == y){
            res = 1;
        }
    }    
    
    return res;
}

void swap(struct s_stat_cell *xp, struct s_stat_cell *yp)  
{  
    struct s_stat_cell temp = *xp;  
    *xp = *yp;  
    *yp = temp;  
}  

struct s_stat_cell *topCellsByTaxi(int numTop){
    struct s_stat_cell map_stat_cells[SO_WIDTH][SO_HEIGTH];
    struct s_stat_cell arrStat[SO_WIDTH * SO_HEIGTH];
    struct s_stat_cell *arrTop;
    int arraySize;
    int x, y, z = 0;
    
    arrTop = malloc(sizeof(struct s_stat_cell) * numTop);
    if(arrTop == (void*)-1){
        printf("\nErrore fatale durante topCellsByTaxi(), arrTop = malloc(size), errno = %s \n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    readStatMap(STOPCELS, map_stat_cells);
    
    for(x = 0; x < SO_WIDTH; x++){
        for(y = 0; y < SO_HEIGTH; y++){
            arrStat[z] = map_stat_cells[x][y];
            z++;
        }
    }
    
    
    for (x = 0; x < SO_WIDTH*SO_HEIGTH-1; x++){ 
        for (y = 0; y < SO_WIDTH*SO_HEIGTH-x-1; y++){
            if (arrStat[y].num_taxi_total < arrStat[y+1].num_taxi_total)
                swap(&arrStat[y], &arrStat[y+1]);  
        }
    }
    
    for(x = 0; x < numTop; x++){
        arrTop[x] = arrStat[x];
    }
    
    return arrTop;
}

struct s_stat_cell *topCellsBySource(int numTop){
    struct s_stat_cell map_stat_cells[SO_WIDTH][SO_HEIGTH];
    struct s_stat_cell arrStat[SO_WIDTH * SO_HEIGTH];
    struct s_stat_cell *arrTop;
    int arraySize;
    int x, y, z = 0;
    
    arrTop = malloc(sizeof(struct s_stat_cell) * numTop);
    if(arrTop == (void*)-1){
        printf("\nErrore fatale durante topCellsBySource(), arrTop = malloc(size), errno = %s \n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    readStatMap(SSOURCES, map_stat_cells);
    
    for(x = 0; x < SO_WIDTH; x++){
        for(y = 0; y < SO_HEIGTH; y++){
            arrStat[z] = map_stat_cells[x][y];
            z++;
        }
    }
    
    
    for (x = 0; x < SO_WIDTH*SO_HEIGTH-1; x++){ 
        for (y = 0; y < SO_WIDTH*SO_HEIGTH-x-1; y++){
            if (arrStat[y].num_source_used < arrStat[y+1].num_source_used)
                swap(&arrStat[y], &arrStat[y+1]);  
        }
    }
    
    for(x = 0; x < numTop; x++){
        arrTop[x] = arrStat[x];
    }
    
    return arrTop;
}

void readStatMap(int statType, struct s_stat_cell statReturn[SO_WIDTH][SO_HEIGTH]){
    key_t key = ftok("./", statType);
    struct s_stat_cell*** statPointer;
    
    resSemStat(statType);
    
    if(statType == SSOURCES || statType == STOPCELS){
        int i, j;
        int id = shmget(key, 0, 0666 | IPC_CREAT);
        
        statPointer = shmat(id ,NULL, 0);
        
        for(j = 0; j < SO_HEIGTH; j++){
            for(i = 0; i < SO_WIDTH; i++){
                statReturn[i][j] = *statPointer[i][j];
            }
        }
        
        fflush(stdout);
    }else{
        printf("\nErrore fatale durante readStatMap(%d): non puoi usare questa funzione con questo tipo\n", statType);
        exit(EXIT_FAILURE);
    }
    
    
    relSemStat(statType);
}

int readStatInt(int statType){
    key_t key = ftok("./", statType);
    
    resSemStat(statType);
        
    if(statType == SSUCCESS || statType == SIGNORED || statType == SABORTED){
        int *statPointer;
        int id;
        id = shmget(key, sizeof(int), 0666);
        if(id == -1){
            printf("\nErrore fatale durante readStatInt(), shmget(%X, size, 0666), errno = %s\n", key, strerror(errno));
            exit(EXIT_FAILURE);
        }
        statPointer = shmat(id,NULL, 0);
        relSemStat(statType);
        if(statPointer == (void*)-1){
            printf("\nErrore fatale durante readStatInt(), shmget(%X, size, 0666), errno = %s\n", key, strerror(errno));
            exit(EXIT_FAILURE);
        }
        return *statPointer;
    }else{
        printf("\nErrore fatale durante readStatInt(%d): non puoi usare questa funzione con questo tipo\n", statType);
        exit(EXIT_FAILURE);
    }
    
}

void readStatTaxi(int statType, struct s_stat_taxi *taxi){
    key_t key = ftok("./", statType);
    
    
    if(statType == STAXCELS || statType == STAXTIME || statType == STAXREQS){
        int id;
        struct s_stat_taxi* statPointer;
        resSemStat(statType);
        
        id = shmget(key, 0, 0666);
        if(id == -1){
            printf("\nErrore fatale durante readStatTaxi(), shmget(%X, 0, 0666), errno = %s\n", key, strerror(errno));
            exit(EXIT_FAILURE);
        }
        
        statPointer =  (struct s_stat_taxi *)shmat(id ,NULL, 0);
        if(statPointer == (void*)-1){
            printf("\nErrore fatale durante readStatTaxi(), shmget(%X, size, 0666), errno = %s\n", key, strerror(errno));
            exit(EXIT_FAILURE);
        }
        
        taxi->taxi = statPointer->taxi;
        taxi->time = statPointer->time;
        taxi->travelled_cells = statPointer->travelled_cells;
        taxi->num_reqs = statPointer->num_reqs;
        relSemStat(statType);
    
    }else{
        printf("\nErrore fatale durante readStatTaxi(%d): non puoi usare questa funzione con questo tipo\n", statType);
        exit(EXIT_FAILURE);
    }
}

int destroyStats(){
    int i, x, y;
    int idi, idj;
    
    for(i = 0; i < SO_HEIGTH * SO_WIDTH + SO_WIDTH; i++){
        int key = ftok("./libraries/map.c", i);
        int id = shmget(key, 0, 0666 | IPC_CREAT);
        if(id == -1){
            printf("\nErrore fatale durante destroyStats(), shmget(%X, 0, 0666), errno = %s\n", key, strerror(errno));
            exit(EXIT_FAILURE);
        }
        if(shmctl(id, IPC_RMID, NULL) == -1){
            printf("\nErrore fatale durante destroyStats(), shmctl(%d, IPC_RMID, NULL), errno = %s\n", id, strerror(errno));
            exit(EXIT_FAILURE);
        }
    }
    
    for(i = 0; i < SO_HEIGTH * SO_WIDTH + SO_WIDTH; i++){
        int key = ftok("./libraries/stats.c", i);
        int id = shmget(key, 0, 0666 | IPC_CREAT);
        if(id == -1){
            printf("\nErrore fatale durante destroyStats(), shmget(%X, 0, 0666), errno = %s\n", key, strerror(errno));
            exit(EXIT_FAILURE);
        }
        if(shmctl(id, IPC_RMID, NULL) == -1){
            printf("\nErrore fatale durante destroyStats(), shmctl(%d, IPC_RMID, NULL), errno = %s\n", id, strerror(errno));
            exit(EXIT_FAILURE);
        }
    }
    
    for(i = 0; i < 8; i++){
        int key = ftok("./", i);
        int id = shmget(key, 0, 0666 | IPC_CREAT);
        if(id == -1){
            printf("\nErrore fatale durante destroyStats(), shmget(%X, 0, 0666), errno = %s\n", key, strerror(errno));
            exit(EXIT_FAILURE);
        }
        if(shmctl(id, IPC_RMID, NULL) == -1){
            printf("\nErrore fatale durante destroyStats(), shmctl(%d, IPC_RMID, NULL), errno = %s\n", id, strerror(errno));
            exit(EXIT_FAILURE);
        }
    }
    
    desSemStat();
}

/*FINE PARTE STATISTICHE*/


















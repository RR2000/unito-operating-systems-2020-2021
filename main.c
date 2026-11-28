#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/stat.h>
#include <sys/shm.h>
#include <string.h>
#include <errno.h>
#include "libraries/map.h"
#include "libraries/messages.h"
#include "libraries/semaphore.h"
#include "libraries/stats.h"

struct timespec {
    time_t sec;        /* seconds */
    long   nsec;       /* nanoseconds */
};

int terminated = 0;
void handler_duration(int signum){
    if(signum == SIGALRM){
        terminated = 1;
    }
}

int taxi_requested = 0;
void handler_taxi_request(int signum){
    if(signum == SIGUSR1){
        taxi_requested = 1;
    }
}


int main(int argv, char *args[]){
    struct s_map map;
    struct s_stat_taxi tempTaxi;
    struct s_stat_cell map_stat_cells[SO_WIDTH][SO_HEIGTH], map_stat_sources[SO_WIDTH][SO_HEIGTH]; 
    struct s_stat_cell *topCells;
    struct s_stat_cell *topSources;
    int taxi_count, sources_count = 0;
    int x, y, risposta, pidfsource;
    
    int SO_TAXI;
    int SO_DURATION; /*secondi*/ /*da aggiungere nell'input*/
    int SO_TIMEOUT; /*secondi*/
    int SO_TOP_CELLS;
    
    system("ipcrm -a");
    
    do{
        system("clear");
        printf("USARE PRESET? \n0)No\n1)Si\nRisposta: ");
        scanf("%d", &risposta);
    }while(risposta !=0 && risposta != 1);
    
    /*LE TOP CELLES SONO QUANTE NE VUOLE MOSTRARE NON DEVO MOSTRARE LA MAPPA*/
    
    if(risposta == 0){
        printf("Inserire quantita' taxi: ");
        scanf("%d", &SO_TAXI);
        
        printf("Inserire quantita' punti generazione taxi: ");
        scanf("%d", &map.SO_SOURCES);
        
        printf("Inserire quantita' palazzi: ");
        scanf("%d", &map.SO_HOLES);
        
        printf("Inserire capacita' minima di passaggio di ogni cella: ");
        scanf("%d", &map.SO_CAP_MIN);
        
        printf("Inserire capacita' massima di passaggio di ogni cella: ");
        scanf("%d", &map.SO_CAP_MAX);
        
        printf("Inserire tempo minimo di passaggio di ogni cella in ns: ");
        scanf("%ld", &map.SO_TIMENSEC_MIN);
        
        printf("Inserire tempo massimo di passaggio di ogni cella in ns: ");
        scanf("%ld", &map.SO_TIMENSEC_MAX);
        
        printf("Inserire tempo timeout taxi fermo in sec: ");
        scanf("%d", &SO_TIMEOUT);
        
        printf("Inserire tempo durata simulazione in sec: ");
        scanf("%d", &SO_DURATION);
        
        printf("Inserire quantita' celle piu' attraversate da mostrare: ");
        scanf("%d", &SO_TOP_CELLS);
    }else if(risposta == 1){
        do{
        printf("Quale preset vuoi utilizzare?\nSI DEVE COMUNQUE MODIFICARE LA DIMENSIONE DELLA MAPPA PRIMA DELLA COMPILAZIONE\n0)Dense\n1)Large\nRisposta: ");
        scanf("%d", &risposta);
        }while(risposta !=0 && risposta != 1);
        
        if(risposta == 0){ /*Dense*/
            SO_TAXI = 1000;
            SO_DURATION = 20;
            SO_TIMEOUT = 3;
            SO_TOP_CELLS = 40;
            map.SO_HOLES = 50;
            map.SO_SOURCES = 10;
            map.SO_TIMENSEC_MIN = 10000000;
            map.SO_TIMENSEC_MAX = 100000000;
            map.SO_CAP_MIN = 3;
            map.SO_CAP_MAX = 5;
        }else if(risposta == 1){ /*Large*/
            SO_TAXI = 1000;
            SO_DURATION = 20;
            SO_TIMEOUT = 3;
            SO_TOP_CELLS = 40;
            map.SO_HOLES = 10;
            map.SO_SOURCES = 190;
            map.SO_TIMENSEC_MIN = 10000000;
            map.SO_TIMENSEC_MAX = 100000000;
            map.SO_CAP_MIN = 3;
            map.SO_CAP_MAX = 5;
        }
    }
    
    system("clear");
    
    populateMap(&map);
    createInitSemByMap(map);
    initStat();
    printf("Numero cella - Massimo numero taxi - E' una sorgente?\n");
    printMap(map);
    
    getchar();
    printf("Questa è la mappa che e' stata creata... Premere invio per continuare...");
    getchar(); 
    
    
    /*Creo taxi che controllano se sono in un source. Nel caso in cui lo sono impostano x e y della rispettiva source a -1*/
    /*Processi taxi*/
    for(taxi_count = 0; taxi_count < SO_TAXI; taxi_count++){
        int pid_taxi = fork();
        if(pid_taxi == -1){/*FAILED*/
            printf("Errore durante la creazione del processo Taxi %d\n", taxi_count);
            exit(EXIT_FAILURE);
        }else if(pid_taxi == 0){/*CHILD i.e. Taxi n*/
            int num_customers = 0, travelled_cells;
            double longest_travel_time = -1, travel_time;
            
            struct s_point taxi_position;
            srand(getpid());
            
            alarm(SO_DURATION);
            signal(SIGALRM, handler_duration);
            
            genValidPosition(map, &taxi_position.x, &taxi_position.y);
            
            while(terminated != 1){
                struct s_point source, dest;
                struct s_cell next;
                union u_stats uno, this_taxi;
                uno.value = 1;
                if(reciveRequest(&source, &dest) != -1){
                    int error = 0;
                    if(source.x == taxi_position.x && source.y == taxi_position.y){/*Qui ci va la parte per gestire il percorso ed arrivare a destinazione*/
                        incStatMap(SSOURCES, taxi_position.x, taxi_position.y);
                        travel_time = 0;
                        travelled_cells = 0;
                        while(((dest.x != taxi_position.x) || (dest.y != taxi_position.y)) && error == 0){ /*TAXI SI MUOVE IN 'CERCA' DELLA DESTINAZIONE*/
                            struct timespec delta = {0 /*secs*/, 0 /*nanosecs*/};
                            next = nextCell(map, taxi_position.x, taxi_position.y, dest.x, dest.y);
                            
                            if((next.x == -1 && next.y == -1) || terminated){
                                error = 1;
                            }
							
                            if(error == 0){
                                reserveSemaphore(next.sem_num, SO_TIMEOUT);
                                if(errno == 0){
                                    taxi_position.x = next.x;
                                    taxi_position.y = next.y;
                                    
                                    incStatMap(STOPCELS, taxi_position.x, taxi_position.y);
                                    
                                    travelled_cells++;
                                    travel_time += (double)next.crossing_time;
                                    delta.nsec = next.crossing_time;
                                    nanosleep(&delta, &delta);
                                    
                                    releaseSemaphore(next.sem_num);
                                    decStatMap(STOPCELS, taxi_position.x, taxi_position.y);
                                }else{
                                    /*genValidPosition(map, &taxi_position.x, &taxi_position.y);*/ /*il taxi si teletrasporta*/
                                    error = 1;
                                }
                            }
                        }
                        
                        num_customers++;
                        
                        if(errno == 0 && error == 0){/*Successo*/
                            incStat(SSUCCESS);
                            maxStat(STAXCELS, travelled_cells, taxi_count);
                            maxStat(STAXTIME, travel_time, taxi_count);
                        }else if(errno == 11 || error == 1){/*Aborted*/
                            incStat(SABORTED);
                        }
                    }else{/*Inevaso*/
                        incStat(SIGNORED);
                    }
                }
            }
            
            maxStat(STAXREQS, num_customers, taxi_count);
            exit(EXIT_SUCCESS);
        }
    }
    
    while(sources_count < map.SO_SOURCES){
        for(x = 0; x < sizeof(map.cells)/sizeof(map.cells[0]); x++){
            for(y = 0; y < sizeof(map.cells[x])/sizeof(map.cells[x][0]); y++){
                if(map.cells[x][y].source == 1){/*se e' una cella sorgente*/
                    int pid_sources = fork();
                    if(sources_count == 0)
                        pidfsource = pid_sources;
                    sources_count++;
                    if(pid_sources == -1){
                        printf("Errore durante la creazione del processo Sources %d\n", sources_count);
                        exit(EXIT_FAILURE);
                    }else if(pid_sources == 0){/*CHILD i.e. Source*/
                        struct s_point dest, source; 
                        struct timespec delta = { 0/*secs*/, 100000000 /*nanosecs*/}; 
                        source.x = map.cells[x][y].x;
                        source.y = map.cells[x][y].y;
                        
                        /*printf("%d, %d - %d\n", getpid(), source.x, source.y);*/
                        
                        alarm(SO_DURATION);
                        signal(SIGALRM, handler_duration);
                        signal(SIGUSR1, handler_taxi_request);
                        
                        srand(getpid());
                        
                        while(terminated != 1){
                            if(taxi_requested == 0){
                                genValidPosition(map, &dest.x, &dest.y);
                                sendRequest(source, dest);
                                nanosleep(&delta, &delta);
                            }else{
                                printf("TAXI RICHIESTO DA UTENTE!\n");
                                genValidPosition(map, &dest.x, &dest.y);
                                sendRequest(source, dest);
                                taxi_requested = 0;
                                signal(SIGUSR1, handler_taxi_request);
                            }
                        }
                       
                        exit(EXIT_SUCCESS);
                    }
                }
            }
        }
    }
    
    
    if(fork() == 0){ /*visualizza stats ogni sec*/
        struct s_stat_cell map_stat[SO_WIDTH][SO_HEIGTH]; 
        int i;
        for(i = 0; i < SO_DURATION; i++){
            system("clear");
            
            printf("I processi sources possono generare richieste aggiuntive\nSi può provare con \"kill -SIGUSR1 %d\" per creare una nuova richiesta\n", pidfsource);
            readStatMap(STOPCELS, map_stat);
            for(x = 0; x < SO_WIDTH; x++){
                for(y = 0; y < SO_HEIGTH; y++){
                    int num_taxi_now = map_stat[x][y].num_taxi_now;
                    
                    
                    printf("|");
                    
                    if(map.cells[x][y].capacity == -1){
                        printf("###");
                    }else{
                        if(num_taxi_now < 10)
                            printf("0");
                        if(num_taxi_now < 100)
                            printf("0");
                        printf("%d", num_taxi_now);
                    }
                }
                printf("|\n");
            }
            sleep(1);
        }
        exit(EXIT_SUCCESS);
    }
    
    while(wait(NULL) != -1);
    
    system("clear");
            
    printf("Numero successi: %d\n", readStatInt(SSUCCESS));
    printf("Numero  inevasi: %d\n", readStatInt(SIGNORED));
    printf("Numero abortiti: %d\n", readStatInt(SABORTED));
    
    readStatMap(STOPCELS, map_stat_cells);
    readStatMap(SSOURCES, map_stat_sources);
    
    topCells = topCellsByTaxi(SO_TOP_CELLS);
    topSources = topCellsBySource(SO_TOP_CELLS);
    
    printf("\033[0;34mTOP %d CELLS\033[0m\n", SO_TOP_CELLS); /*blu*/
    printf("\033[0;32mTOP %d SOURCES\033[0m\n", SO_TOP_CELLS); /*verde*/
    
    for(x = 0; x < SO_WIDTH; x++){
        for(y = 0; y < SO_HEIGTH; y++){
            int num_taxi_total = map_stat_cells[x][y].num_taxi_total; /*DEVE RITORNARE IL VALORE NON IL PUNTATORE*/
            int num_source_used = map_stat_sources[x][y].num_source_used;
            
            printf("| ");
            
            if(map.cells[x][y].capacity == -1){
                printf("\033[1m###-###\033[0m "); /*grassetto*/
            }else{
                if(containsCell(topCells, SO_TOP_CELLS, x, y) == 1){
                    printf("\033[0;34m"); /*print blu*/
                }
                if(num_taxi_total < 10)
                    printf("0");
                if(num_taxi_total < 100)
                    printf("0");
                printf("%d\033[0m-", num_taxi_total);
                
                if(containsCell(topSources, SO_TOP_CELLS, x, y) == 1){
                    printf("\033[0;32m"); /*print verde*/
                }
                if(num_source_used < 10)
                    printf("0");
                if(num_source_used < 100)
                    printf("0");
                printf("%d\033[0m ", num_source_used);
            }
        }
        printf("|\n");
    }
    
    
    readStatTaxi(STAXCELS, &tempTaxi);
    printf("Maggior numero di celle:          taxi(%d) - %d celle\n", tempTaxi.taxi, tempTaxi.travelled_cells);
    
    readStatTaxi(STAXTIME, &tempTaxi);
    printf("Maggior tempo:                    taxi(%d) - %ldns\n",tempTaxi.taxi, tempTaxi.time);
    
    readStatTaxi(STAXREQS, &tempTaxi);
    printf("Maggior numero richieste accolte: taxi(%d) - %d richieste\n", tempTaxi.taxi, tempTaxi.num_reqs);
    
    destroyRequests();
    destroySemaphores();
    destroyStats();
    
    exit(EXIT_SUCCESS);
}



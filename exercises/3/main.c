#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/stat.h> 
#include <sys/signal.h> 

int numero;

void handler(int s){
    printf("\nTEMPO SCADUTO\nIl numero era %d\n", numero);
    exit(0);
}

int main(int argc, char *argv[]) {
    
    if(argc != 3){
        printf("ERRORE NEGLI ARGOMENTI\n");
        printf("Inserire ./nomeProg.out numeroMassimo numeroSecondi\n");
        exit(0);
    }
    
    int maxNumero = atoi(argv[1]);
    int secondi = atoi(argv[2]);
    
    signal(SIGALRM, handler);
    
    srand(getpid());
    numero = rand() % maxNumero;
    
    printf("Hai %i secondi per indovinare il numero da 0 a %i\n", secondi, maxNumero);
    
    int input = -1; 
    do{
        fflush(stdin);
        printf("indovina il numero: ");
        scanf("%i", &input);
        if(input < numero)
            printf("Il numero segreto e' MAGGIORE\n");
        if(input > numero)
            printf("Il numero segreto e' MINORE\n");
    }while(numero != input);
    
    printf("Congratulazioni! Il numero era %d\n", numero);
    
    exit(0);
    
}

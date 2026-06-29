/*************************************************************************************************************************/
/*
  Fakulta Informacnych Technologii VUT v Brne

  Autor: Oliver Golec, xgolec00@stud.fit.vutbr.cz
  Datum: 05. 05. 2020
  Nazov suboru: proj2.c
  Predmet: IOS - Operacne systemy
  Projekt c.2

  Prelozene: gcc (Ubuntu 7.4.0-1ubuntu1~18.04.1) 7.4.0

  Popis: Faneuil Hall Problem - synchronizacia procesov
*/
/**************************************************************************************************************************/


#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <semaphore.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <signal.h>
#include <stdbool.h>
#include <time.h>
#include <fcntl.h>
#include "proj2.h"

#define TIME_LIMIT 2000 // in milliseconds //

int main(int argc, char* argv[]){

    shared_var_init();
    semaphore_init();

    if(arg_control(argc, argv) == false){
        semaphore_dtor();
        shared_mem_dtor();
        return -1;
    }

    FILE *fp = fopen("proj2.out","w");
    setbuf(fp, NULL);

    pid_t judge = fork();

    if(judge == 0){
        judge_process(fp);
    }

    else{
        pid_t child_gen = fork();
        if(child_gen == 0){
            child_generator(fp);
        }

        int status;

        waitpid(judge, &status, 0);

        if(status!=0){

            fclose(fp);
            semaphore_dtor();
            shared_mem_dtor();
            fprintf(stderr, "Process not finished correctly\n");
            return -1;
        }

        waitpid(child_gen, &status, 0);

        if(status!=0){

            fclose(fp);
            semaphore_dtor();
            shared_mem_dtor();
            fprintf(stderr, "Process not finished correctly\n");
            return -1;
        }
    }

    wait(NULL); // parent process waits until all children exit //
    fclose(fp);
    semaphore_dtor();
    shared_mem_dtor();

    return 0;
}

void judge_process(FILE* fp){

    // repeat, until there are no immigrants left //
   while((*imm_count) > 0){

        // Judge has no reason to enter an empty building //
        sem_wait(semaphore->judge_enter);

        if(judge_time > 0){
            usleep(rand() % (judge_time * 1000));
        }

        sem_wait(semaphore->printer);
        fprintf(fp, "%d \t: JUDGE \t: wants to enter\n", (++*action_count));
        sem_post(semaphore->printer);

        sem_wait(semaphore->judge_in);
        sem_wait(semaphore->judge_out);

        sem_wait(semaphore->printer);
        fprintf(fp ,"%d \t: JUDGE \t: enters \t\t: %d \t: %d \t: %d \n", (++*action_count),*imm_in_notreg, *imm_registered, *imm_in);
        sem_post(semaphore->printer);

        sem_wait(semaphore->printer);
        // ensuring that judge will wait for immigrant in case they are not checked //
        if(*imm_in_notreg != *imm_registered){
            fprintf(fp, "%d \t: JUDGE \t: waits for imm \t: %d \t: %d \t: %d \n", (++*action_count),*imm_in_notreg, *imm_registered, *imm_in);
            *judge_waiting = 1;
            sem_post(semaphore->printer);
            sem_wait(semaphore->judge_wait); // Judge waits for immigrant to let them proceed //
        }

        if(*judge_waiting == 1){
            *judge_waiting = 0;
        }
        else{
            sem_post(semaphore->printer);
        }



        sem_wait(semaphore->printer);
        fprintf(fp, "%d \t: JUDGE \t: starts confirmation \t: %d \t: %d \t: %d \n", (++*action_count),*imm_in_notreg, *imm_registered, *imm_in);
        sem_post(semaphore->printer);

        if(judge_decision > 0){
            usleep(rand() % (judge_decision * 1000));
        }

        if(*imm_registered > 0){
            *approved = *imm_registered;
            *imm_count = *imm_count - *imm_registered;
            *imm_in_notreg = 0;
            *imm_registered = 0;
        }

        sem_wait(semaphore->printer);
        fprintf(fp, "%d \t: JUDGE \t: ends confirmation \t: %d \t: %d \t: %d \n", (++*action_count),*imm_in_notreg, *imm_registered, *imm_in);
        sem_post(semaphore->printer);

        // signal for immigrants to pick up their certificate //
        for(int i = 0 ; i < *approved ; ++i){
            sem_post(semaphore->judge_approving);
        }

        if(judge_decision > 0){
            usleep(rand() % (judge_decision * 1000));
        }

        sem_wait(semaphore->printer);
        fprintf(fp, "%d \t: JUDGE \t: leaves \t\t: %d \t: %d \t: %d \n", (++*action_count),*imm_in_notreg, *imm_registered, *imm_in);
        sem_post(semaphore->printer);

        // immigrants can now enter and leave the building //
        sem_post(semaphore->judge_in);
        sem_post(semaphore->judge_out);
    }

    sem_wait(semaphore->printer);
    fprintf(fp, "%d \t: JUDGE \t: finishes\n", (++*action_count));
    sem_post(semaphore->judge_out);
    sem_post(semaphore->printer);

    exit(0);
}

void child_generator(FILE *fp){

    // array of immigrants to be initialized //
    pid_t child[*imm_count];
    int counter = *imm_count;

    for(int i = 0 ; i < counter ; i++){

        if(imm_time > 0){
        usleep(rand() % (imm_time * 1000));
        }

        child[i] = fork();

        if(child[i] == 0){
            child_process(i + 1, fp);
        }
    }

    for(int i = 0 ; i < counter ; i++){

        int status;
        waitpid(child[i], &status, 0);

        if(status != 0){
            fprintf(stderr, "ERROR\n");
            exit(1);
        }
    }

    // immigrant generator process waits for immigrant processes to finish //
    wait(NULL);

    exit(0);
}

void child_process(unsigned int child_id, FILE* fp){

    sem_wait(semaphore->printer);
    fprintf(fp, "%d \t: IMM %d \t: starts\n", (++*action_count), child_id);
    sem_post(semaphore->printer);

    // wait if judge is inside //
    sem_wait(semaphore->judge_in);

    sem_wait(semaphore->printer);
    fprintf(fp, "%d \t: IMM %d \t: enters\t\t: %d\t: %d\t: %d\n", (++*action_count), child_id, ++*imm_in_notreg, *imm_registered, ++*imm_in);
    sem_post(semaphore->printer);

    // let other immigrants enter //
    sem_post(semaphore->judge_in);

    // Let judge know, that there are immigrants to be dealt with //
    if(*imm_in_notreg == 1){
        sem_post(semaphore->judge_enter);
    }

    sem_wait(semaphore->printer);
    fprintf(fp, "%d \t: IMM %d \t: checks \t\t: %d \t: %d \t: %d \n", (++*action_count), child_id, *imm_in_notreg, ++*imm_registered, *imm_in);
    sem_post(semaphore->printer);

    // if judge was waiting for immigrant to check-in, let them proceed //
    if(*judge_waiting > 0){
        sem_post(semaphore->judge_wait);
    }

    // wait for judge to approve all "green cards" in queue //
    sem_wait(semaphore->judge_approving);

    sem_wait(semaphore->printer);
    fprintf(fp, "%d \t: IMM %d \t: wants certificate \t: %d \t: %d \t: %d \n", (++*action_count), child_id, *imm_in_notreg, *imm_registered, *imm_in);
    sem_post(semaphore->printer);

    if(imm_certif > 0){
        usleep(rand() % (imm_certif * 1000));
    }

    sem_wait(semaphore->printer);
    fprintf(fp, "%d \t: IMM %d \t: got certificate \t: %d \t: %d \t: %d \n", (++*action_count), child_id, *imm_in_notreg, *imm_registered, *imm_in);
    sem_post(semaphore->printer);

    // immigrants cannot leave the building while judge is inside //
    sem_wait(semaphore->judge_out);

    sem_wait(semaphore->printer);
    fprintf(fp, "%d \t: IMM %d \t: leaves \t\t: %d \t: %d \t: %d \n", (++*action_count), child_id, *imm_in_notreg, *imm_registered, --*imm_in);
    sem_post(semaphore->printer);

    sem_post(semaphore->judge_out);

    exit(0);
}

bool arg_control(int argc, char** argv){

    if(argc != 6){

        fprintf(stderr, "Incorrect number of arguments\n");
        return false;
    }

    char *ptr;

    for(int i = 0 ; i < 5 ; i++){

        int j = (int)strtol(argv[i + 1], &ptr, 10);

            if(*ptr != '\0'){

                fprintf(stderr, "Incorrect parameters.\n");
                return false;
            }

        switch(i){

            case 0:
                *imm_count = j;
                break;

            case 1:
                imm_time = j;
                break;

            case 2:
                judge_time = j;
                break;

            case 3:
                imm_certif = j;
                break;

            case 4:
                judge_decision = j;
                break;
        }
    }

    if(imm_time >= 0 && imm_time <= TIME_LIMIT &&
       judge_time >= 0 && judge_time <= TIME_LIMIT &&
       imm_certif >= 0 && imm_certif <= TIME_LIMIT &&
       judge_decision >= 0 && judge_decision <= TIME_LIMIT &&
       *imm_count >= 1){return true;}

    fprintf(stderr, "Incorrect parameters.\n");
    return false;
}

void semaphore_init(){

    sem_init(semaphore->judge_in, 1, 1);
    sem_init(semaphore->judge_approving, 1, 0);
    sem_init(semaphore->judge_enter, 1, 0);
    sem_init(semaphore->printer, 1, 1);
    sem_init(semaphore->judge_out, 1, 1);
    sem_init(semaphore->judge_wait, 1, 0);
}

void semaphore_dtor(){

    sem_destroy(semaphore->judge_in);
    sem_destroy(semaphore->judge_out);
    sem_destroy(semaphore->judge_approving);
    sem_destroy(semaphore->judge_enter);
    sem_destroy(semaphore->printer);
    sem_destroy(semaphore->judge_wait);

}

void shared_var_init(){

    //  SEMAPHORES //
    semaphore = mmap(NULL, sizeof(semaphores), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    semaphore->judge_approving = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    semaphore->printer = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    semaphore->judge_enter = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    semaphore->judge_out = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    semaphore->judge_in = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    semaphore->judge_wait = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    //  SHARED VARIABLES   //
    judge_waiting = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    imm_count = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    action_count = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    imm_in_notreg = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    imm_registered = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    imm_in = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    approved = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

}

void shared_mem_dtor(){

    //  SEMAPHORES //
    munmap(semaphore->judge_approving, sizeof(sem_t));
    munmap(semaphore->printer, sizeof(sem_t));
    munmap(semaphore->judge_enter, sizeof(sem_t));
    munmap(semaphore->judge_out, sizeof(sem_t));
    munmap(semaphore->judge_in, sizeof(sem_t));
    munmap(semaphore->judge_wait, sizeof(sem_t));

    //  SHARED VARIABLES   //
    munmap(judge_waiting, sizeof(int));
    munmap(imm_count, sizeof(int));
    munmap(action_count, sizeof(int));
    munmap(imm_in_notreg, sizeof(int));
    munmap(imm_registered, sizeof(int));
    munmap(imm_in, sizeof(int));
    munmap(approved, sizeof(int));

}

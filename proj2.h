/*************************************************************************************************************************/
/*
  Fakulta Informacnych Technologii VUT v Brne

  Autor: Oliver Golec, xgolec00@stud.fit.vutbr.cz
  Datum: 05. 05. 2020
  Nazov suboru: proj2.h
  Predmet: IOS - Operacne systemy
  Projekt c.2

  Prelozene: gcc (Ubuntu 7.4.0-1ubuntu1~18.04.1) 7.4.0

  Popis: Faneuil Hall Problem - synchronizacia procesov
*/
/**************************************************************************************************************************/

#ifndef PROJ2_H_INCLUDED
#define PROJ2_H_INCLUDED

void judge_process(FILE* fp);

// generating immigrants //
void child_generator(FILE *fp);

// process of an immigrant //
void child_process(unsigned int child_id, FILE* fp);

// argument control //
bool arg_control(int argc, char** argv);

// Initializing sem_t using sem_init //
void semaphore_init();

// Deleting sem_t using sem_delete //
void semaphore_dtor();

// MMAP() for all variables (and semaphores) modified simultaneously //
void shared_var_init();

// UNMAP //
void shared_mem_dtor();


typedef struct semaphores{

    // semaphore to ensure no immigrant enters while judge is inside //
    sem_t *judge_in;
    // semaphore to ensure no immigrant leaves while judge is inside //
    sem_t *judge_out;
    // immigrants must wait while judge is approving their "green cards" //
    sem_t *judge_approving;
    // judge enters only if number of immigrants inside is above 0 //
    sem_t *judge_enter;
    // printer provides safe usage for function printf() //
    sem_t *printer;
    // indicator for judge that not every immigrant inside has checked-in //
    sem_t *judge_wait;

}semaphores;

// SHARED MEMORY SEGMENT //

// Number of immigrants left //
int *imm_count;
// Action counter //
int *action_count;
// immigrants that are inside but are not registered, without certificate //
int *imm_in_notreg;
// immigrants inside and registered, without certificate //
int *imm_registered;
// all immigrants inside the building //
int *imm_in;
// variable to determine whether judge is waiting for an immigrant to check-in //
int *judge_waiting;
// number of immigrants with certificate //
int *approved;

semaphores *semaphore;


// program arguments are assigned to the below variables //
int imm_time;
int judge_time;
int judge_decision;
int imm_certif;

#endif // PROJ2_H_INCLUDED

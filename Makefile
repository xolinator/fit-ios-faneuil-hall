#############################################################################################################################
#															    #
# Fakulta Informacnych Technologii VUT v Brne										    #
#														            #
# Autor: Oliver Golec, xgolec00@stud.fit.vutbr.cz									    #
# Datum: 05. 05. 2020													    #
# Nazov suboru: Makefile												    #
# Predmet: IOS - Operacne systemy											    #
# Projekt c.2														    #
#															    #
# Prelozene: gcc (Ubuntu 7.4.0-1ubuntu1~18.04.1) 7.4.0									    #
#															    #
# Projekt: Faneuil Hall Problem - synchronizacia procesov							            #
#															    #
#############################################################################################################################

CC=gcc 
CFLAGS=-g -std=gnu99 -Wall -Wextra -pedantic -Werror -pthread -lrt

proj2: proj2.c proj2.h
		${CC} ${CFLAGS} proj2.c -o proj2

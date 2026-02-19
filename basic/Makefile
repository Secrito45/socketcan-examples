PROGS = can-server can-client

CC = gcc

CFLAGS = -g3 -O0

MKDIR = mkdir -p
CP = cp
INSTALL = install
RM = rm -f
RMDIR = rmdir

SOURCES = main.c
OBJECTS = asd

BUILD_OBJS = build/debug/obj

all: ${BUILD_OBJS} ${PROGS}

####
#	Quide: 
#		$@

canbasic: ${BUILD_OBJS}/main.o
	${CC} ${CFLAGS} -o $@ $^

can-server: ${BUILD_OBJS}/can-server.o
	${CC} ${CFLAGS} -o $@ $^

can-client: ${BUILD_OBJS}/can-client.o
	${CC} ${CFLAGS} -o $@ $^

${BUILD_OBJS}/main.o: src/main.c
	${CC} ${CFLAGS} -c -o $@ $^

${BUILD_OBJS}/can-server.o: src/can-server.c
	${CC} ${CFLAGS} -c -o $@ $^

${BUILD_OBJS}/can-client.o: src/can-client.c
	${CC} ${CFLAGS} -c -o $@ $^

${BUILD_OBJS}:
	${MKDIR} ${BUILD_OBJS}

.PHONY: run clean

run.canbasic: canbasic
	./canbasic

run.server: can-server
	./can-server

run.client: can-client
	./can-client

clean:
	- ${RM} canbasic
	- ${RM} ${BUILD_OBJS}/*

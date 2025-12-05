

GSL_PATH ?= /usr/local/
CC = gcc --coverage	
CFLAGS = -std=c99 -Wall -Wextra -w -fPIC -g3 -g -I$(GSL_PATH)/include -I$(SRCDIR) 
LDFLAGS = -lm -lgsl -lgslcblas -ldl \
          -L$(GSL_PATH)/lib -L$(GSL_PATH)/lib64 \
          -Wl,--rpath=${GSL_PATH}/lib

SRCDIR := src
SRCFILES := $(wildcard $(SRCDIR)/*.c)
OBJFILES := $(patsubst $(SRCDIR)/%.c,%.o,$(SRCFILES)) tst/tests.o

BASIC_OBJECTS := $(SRCDIR)/aux_player.o $(SRCDIR)/display.o $(SRCDIR)/donut_graph.o $(SRCDIR)/normal_graph.o 

all: build

build: server client1 client2 install


server: $(BASIC_OBJECTS) $(SRCDIR)/server.o  
	$(CC) $^ -o $@ $(CFLAGS) $(LDFLAGS)

%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: tst/%.c
	$(CC) $(CFLAGS) -c $< -o $@




client1: $(SRCDIR)/player.c $(SRCDIR)/aux_player.c 
	$(CC) -c $(SRCDIR)/aux_player.c $(CFLAGS) -o aux_player.o
	$(CC) -shared -fPIC $(CFLAGS) $(SRCDIR)/player.c -o client1.so $(LDFLAGS) aux_player.o

client2: $(SRCDIR)/player2.c 
	$(CC) -shared -fPIC -o client2.so $(SRCDIR)/player2.c $(CFLAGS) $(LDFLAGS)



alltests: $(filter-out server.o player.o, $(OBJFILES))
	$(CC) $^ -o $@ $(CFLAGS) $(LDFLAGS) -lgcov
        

test: alltests
	if [ -f tst/tests.gcno ]; then mv tst/tests.gcno . ; fi

install: server client1 client2 alltests
	mv server install/server
	mv alltests install/alltests
	mv *.so install/
	if [ -f tst/player.gcno ]; then rm tst/player.gcno ; fi
	       	
        


clean: 
	rm -f *~ $(SRCDIR)/*~ install/* *.o server *.so $(SRCDIR)/*.o alltests tst/*.o src/*.gcno *.gcno tst/*.gcno *.gcda src/*.gcda tst/*.gcda
CC = g++
CFLAGS = -std=c++11

all: c_stock_market

c_stock_market: main.o utils.o product.o user.o admin.o
	$(CC) $(CFLAGS) -o c_stock_market main.o utils.o product.o user.o admin.o

main.o: main.cpp data.h utils.h user.h
	$(CC) $(CFLAGS) -c main.cpp

utils.o: utils.cpp utils.h data.h
	$(CC) $(CFLAGS) -c utils.cpp

product.o: product.cpp product.h utils.h data.h
	$(CC) $(CFLAGS) -c product.cpp

user.o: user.cpp user.h utils.h data.h product.h
	$(CC) $(CFLAGS) -c user.cpp

admin.o: admin.cpp admin.h utils.h data.h user.h product.h
	$(CC) $(CFLAGS) -c admin.cpp

clean:
	rm -f *.o c_stock_market
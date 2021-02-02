all:
	gcc -std=c89 -pedantic main.c -o main.o -c
	gcc -std=c89 -pedantic msg_int/intf_rcv.c -o msg_int/intf_rcv.o -c
	gcc -std=c89 -pedantic msg_int/intf_snd.c -o msg_int/intf_snd.o -c
	gcc -std=c89 -pedantic -o Program main.o msg_int/intf_rcv.o msg_int/intf_snd.o
	
	
	
	

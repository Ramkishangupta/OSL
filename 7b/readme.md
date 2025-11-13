g++ server.cpp -o server
g++ client.cpp -o client


fir se bol raha hu 2 terminal

first terminal:- ./server (run server)
(run karne ke baad type some message ) :- Hello from Shared Memory!


second terminal:- ./client 

(output)
Message read from shared memory:
Hello from Shared Memory!



working:
Shared memory creation: shmget(key, 1024, 0666 | IPC_CREAT);

Attach to shared memory: shmat(shmid, NULL, 0);

Write message (server): strcpy(str, msg.c_str());

Read message (client): cout << str;

Detach: shmdt(str);

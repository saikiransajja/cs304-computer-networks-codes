#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 256

struct msgbuffer
{
    long type; // Use the message type to identify the sender (client)
    char msgtext[MAX_MSG_SIZE];
};

struct argm
{
    int a;
    int b[3];
    int c[3];
};

// Function to handle receiving messages and sending them back to the client
void *receive_messages(void *arg)
{
    int msqid=*(int *)arg;
    struct msgbuffer buffer;

    // int x = *(int*)arg;
    while (1)
    {
        ssize_t bytes_read = msgrcv(msqid, &buffer, sizeof(buffer), 0, 0);
        // if (bytes_read >= 0)
        // {
            printf("Received from client %d : %s", (int)buffer.type, buffer.msgtext);
            // for(int j=0; j<3; j++){
            //    if(server_mq->c[j] != (int)buffer.type)
            //    msgsnd(server_mq->b[j], &buffer, strlen(buffer.msgtext) + 1, 0);
            // }
        // }
    }

    return NULL;
}

int main()
{
    int server_mq_ids[3];
    int msqid;
    key_t key;
    key=ftok("/tmp", 'B');
    if(key==-1){
        perror("ftok");
        exit(EXIT_FAILURE);
    }
    msqid=msgget(key, IPC_CREAT|0666);
    if(msqid==-1){
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // for (int i = 0; i < 3; i++)
    // {
    //     key_t client_key = ftok("/tmp", (char)('X' + i)); // Generate unique keys for clients
    //     if (client_key == -1)
    //     {
    //         perror("ftok");
    //         exit(1);
    //     }

    //     int server_mq = msgget(client_key, IPC_CREAT | 0666);
    //     if (server_mq == -1)
    //     {
    //         perror("msgget");
    //         exit(1);
    //     }
    //     server_mq_ids[i] = server_mq;
    // }

    // int client_mq_ids[3];
    // for (int i = 0; i < 3; i++)
    // {
    //     key_t client_key = ftok("/tmp", (char)('B' + i)); // Generate unique keys for clients
    //     if (client_key == -1)
    //     {
    //         perror("ftok");
    //         exit(1);
    //     }

    //     int client_mq = msgget(client_key, IPC_CREAT | 0666);
    //     if (client_mq == -1)
    //     {
    //         perror("msgget");
    //         exit(1);
    //     }
    //     client_mq_ids[i] = client_mq;
    // }

    // Create a thread for receiving messages
    pthread_t thread;
    if(pthread_create(&thread, NULL, &receive_messages, &msqid)){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    pthread_join(thread, NULL);
    msgctl(msqid, IPC_RMID, NULL);
    // struct argm obj[3];
    // for (int i = 0; i < 3; i++)
    // {
    //     obj[i].a = client_mq_ids[i];
    //     for (int j = 0; j < 3; j++)
    //     {
    //         obj[i].b[j] = server_mq_ids[j];
    //         obj[i].c[j] = j + 1;
    //     }
    // }
    // pthread_t receive_thread[3];
    // for (int i = 0; i < 3; i++)
    // {

    //     if (pthread_create(&receive_thread[i], NULL, &receive_messages, &obj[i]) != 0)
    //     {
    //         perror("pthread_create");
    //         exit(1);
    //     }
    // }

    // // Main server loop (you can add commands or other logic here)
    // for (int i = 0; i < 3; i++)
    // {
    //     pthread_join(receive_thread[i], NULL);
    // }

    // // Clean up
    // for (int i = 0; i < 3; i++)
    //     msgctl(server_mq_ids[i], IPC_RMID, NULL);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 256

struct msgbuffer {
    long type; // Use the message type to identify the sender (client)
    char msgtext[MAX_MSG_SIZE];
};

// Function to handle sending messages
void *send_messages(void *arg) {
    int client_mq = *(int *)arg;
    struct msgbuffer message;

    while (1) {
        printf("Enter a message to send to the server \n: ");
        fgets(message.msgtext, sizeof(message.msgtext), stdin);

        if (strcmp(message.msgtext, "exit\n") == 0) {
            break;
        }

        // Send the message to the server
        message.type = 3; // Use the same message type for all clients
        msgsnd(client_mq, &message, strlen(message.msgtext) + 1, 0);
    }

    return NULL;
}

// Function to handle receiving responses
void *receive_responses(void *arg) {
    int client_mq = *(int *)arg;
    struct msgbuffer response;

   while (1) {
        ssize_t bytes_read = msgrcv(client_mq, &response, sizeof(struct msgbuffer) - sizeof(long), 0, 0);
        if (bytes_read >= 0) {
            response.msgtext[bytes_read] = '\0';
            printf("Received from server: %s\n", response.msgtext);
        }
    }

    return NULL;
}

int main() {
    key_t key = ftok("/tmp", 'Z'); // Use the same key as the server
    key_t alpha = ftok("/tmp", 'D');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    int client_mq = msgget(key, IPC_CREAT | 0666);
    int client = msgget(alpha, IPC_CREAT | 0666);
    if (client_mq == -1) {
        perror("msgget");
        exit(1);
    }

    // Create threads for sending and receiving messages
    pthread_t send_thread, receive_thread;

    if (pthread_create(&send_thread, NULL, send_messages, &client) != 0 ||
        pthread_create(&receive_thread, NULL, receive_responses, &client_mq) != 0) {
        perror("pthread_create");
        exit(1);
    }

    // Wait for the send thread to finish
    pthread_join(send_thread, NULL);
    pthread_join(receive_thread, NULL);
    return 0;
}

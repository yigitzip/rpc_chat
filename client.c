#include "chat.h"

#include <stdio.h>

#include <stdlib.h>

#include <string.h>
 
// Updated function names to avoid conflicts

void client_register(CLIENT *client, char *name) {

    int *result = register_client_1(&name, client);

    if (*result == 1) {

        printf("Successfully registered as %s.\n", name);

    } else {

        printf("Client name already in use.\n");

    }

}
 
void client_send_message(CLIENT *client, char *sender) {

    Message msg;

    msg.sender = sender;
 
    printf("Enter recipient: ");

    char recipient[256]; // Temporary buffer for input

    scanf("%255s", recipient);

    msg.recipient = strdup(recipient); // Allocate memory for recipient
 
    printf("Enter message: ");

    getchar(); // Consume newline character

    char content[1024]; // Temporary buffer for message content

    fgets(content, sizeof(content), stdin);

    content[strcspn(content, "\n")] = '\0'; // Remove trailing newline

    msg.content = strdup(content); // Allocate memory for content
 
    int *result = send_message_1(&msg, client);

    if (*result == 1) {

        printf("Message sent successfully.\n");

    } else {

        printf("Failed to send message. Recipient not found.\n");

    }
 
    // Free allocated memory

    free(msg.recipient);

    free(msg.content);

}
 
void client_fetch_message(CLIENT *client, char *name) {

    Message *msg = fetch_message_1(&name, client);

    if (msg) {

        printf("[%s]: %s\n", msg->sender, msg->content);

    } else {

        printf("No new messages.\n");

    }

}
 
int main(int argc, char *argv[]) {

    if (argc != 3) {

        fprintf(stderr, "Usage: %s <host> <client_name>\n", argv[0]);

        exit(1);

    }
 
    CLIENT *client = clnt_create(argv[1], CHAT_PROG, CHAT_VERS, "tcp");

    if (!client) {

        clnt_pcreateerror(argv[1]);

        exit(1);

    }
 
    char *client_name = argv[2];

    client_register(client, client_name);
 
    while (1) {

        printf("1. Send Message\n2. Fetch Messages\n3. Exit\n");

        int choice;

        scanf("%d", &choice);
 
        if (choice == 1) {

            client_send_message(client, client_name);

        } else if (choice == 2) {

            client_fetch_message(client, client_name);

        } else if (choice == 3) {

            break;

        } else {

            printf("Invalid choice.\n");

        }

    }
 
    clnt_destroy(client);

    return 0;

}
 

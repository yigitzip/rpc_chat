#include "chat.h"

#include <stdio.h>

#include <stdlib.h>

#include <string.h>
 
// A global variable to hold the latest message

static Message last_message;
 
// Register a client (dummy implementation)

int *register_client_1_svc(char **name, struct svc_req *req) {

    static int result;

    printf("Registering client: %s\n", *name);

    result = 1; // Success

    return &result;

}
 
// Send a message

int *send_message_1_svc(Message *msg, struct svc_req *req) {

    static int result;

    printf("Message from %s to %s: %s\n", msg->sender, msg->recipient, msg->content);
 
    // Store the message in the global variable

    last_message.sender = strdup(msg->sender);

    last_message.recipient = strdup(msg->recipient);

    last_message.content = strdup(msg->content);
 
    result = 1; // Success

    return &result;

}
 
// Fetch the last message

Message *fetch_message_1_svc(char **recipient, struct svc_req *req) {

    printf("Fetching messages for: %s\n", *recipient);
 
    // Check if the recipient matches

    if (last_message.recipient && strcmp(last_message.recipient, *recipient) == 0) {

        return &last_message;

    }
 
    return NULL; // No messages

}
 

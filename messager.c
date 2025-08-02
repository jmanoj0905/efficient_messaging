#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAXMESSAGES 100
#define hours 10
#define minutes 30
#define seconds 0

typedef struct MSG{
    char *text;
    struct{
        int hr;
        int mins;
        int sec;
    }timesent;
    int message_id;
    struct MSG *link;
}message_t;

typedef struct CHAT{
    char *chatName;
    int noOfPeople;
    int noOfMessages;
    message_t *allMessages[MAXMESSAGES];
}chat_t;

unsigned long getHash(const char *);
message_t *createMessage(int , char *, int, int, int);
void newChat(chat_t ***, int *);
void appendMessage(chat_t *, message_t *);
void displayMessages(chat_t *);
void chatOptions(chat_t ***, int *);
void searchMessage(chat_t *, char *);
void deleteMessage(chat_t *, char *);

int main(){
    int numChats = 0;
    chat_t **allChats = NULL;
    int ch = 0;
    do{
        printf("\nMAIN MENU\n1)Create New Chat\n2)Select Contact\n3)Exit\nChoice : ");
        scanf("%d",&ch);
        getchar();
        switch(ch){
        case 1:
            newChat(&allChats, &numChats);
            break;

        case 2:
            chatOptions(&allChats, &numChats);
            break;

        default:
            break;
        }
    }while(ch != 3);

    for(int i = 0; i < numChats; i++){
        free(allChats[i]);
    }
    free(allChats);
    return 0;
}

void chatOptions(chat_t ***allChats, int *numChats){
    printf("\n\nCHAT OPTIONS : \n");
    int ch = 0;
    for(int i = 0; i < *numChats; i++){
        printf("%d) %s\n", i + 1, (*allChats)[i] -> chatName);
    }
    printf("Enter your choice: ");
    scanf("%d", &ch);
    getchar();

    while(ch < 1 || ch > *numChats){
        printf("Enter a valid choice: ");
        scanf("%d", &ch);
        getchar();
    }

    chat_t *selectedChat = (*allChats)[ch - 1];
    int message_id, innerChoice;
    char textMessage[256];
    do{
        printf("\n1)Send Message\n2)Display all messages\n3)Search in chat\n4)Delete message\n5)Exit\nEnter your choice: ");
        scanf("%d", &innerChoice);
        getchar();

        switch(innerChoice){
            case 1:
            printf("\nEnter your messages (type 'leaveChat123' to exit): \n");
                while(1){
                    printf("- ");
                    if(fgets(textMessage, sizeof(textMessage), stdin) == NULL){
                        printf("Error reading input\n");
                        continue;
                    }
                    textMessage[strcspn(textMessage, "\n")] = '\0';

                    if(strcmp(textMessage, "leaveChat123") == 0){
                        printf("Exiting message input...\n");
                        break;
                    }
                    message_id = getHash(textMessage); //! The id will be the unique hash
                    message_t *newMessage = createMessage(message_id, textMessage, hours, minutes, seconds);
                    appendMessage(selectedChat, newMessage);
                }
                break;

            case 2:
                displayMessages(selectedChat);
                break;
            
            case 3:
                printf("\nEnter the message you are looking for : ");
                printf("- ");
                if(fgets(textMessage, sizeof(textMessage), stdin) == NULL){
                    printf("Error reading input\n");
                    continue;
                }
                textMessage[strcspn(textMessage, "\n")] = '\0';
                searchMessage(selectedChat, textMessage);
                break;

            case 4:
                printf("\nEnter the message you want to delete : ");
                printf("- ");
                if(fgets(textMessage, sizeof(textMessage), stdin) == NULL){
                    printf("Error reading input\n");
                    continue;
                }
                textMessage[strcspn(textMessage, "\n")] = '\0';
                deleteMessage(selectedChat, textMessage);
                break;

            default:
                break;
        }
    }while(innerChoice != 5);
}

void displayMessages(chat_t *Chat){
    printf("\nChats of %s:\n", Chat -> chatName);
    for(int i = 0; i < MAXMESSAGES; i++){
        message_t *currMessage = Chat -> allMessages[i];
        while(currMessage != NULL){
            printf("Message ID: %d, Time: %02d:%02d:%02d, Message: %s\n",
                    currMessage -> message_id,
                    currMessage -> timesent.hr,
                    currMessage -> timesent.mins,
                    currMessage -> timesent.sec,
                    currMessage -> text);
            currMessage = currMessage -> link;
        }
    }
}

void newChat(chat_t ***allChats, int *numChats){
    char chatName[51];

    //? Increasing the all chats size
    *allChats = (chat_t **)realloc(*allChats, (*numChats + 1) * sizeof(chat_t *));
    if(*allChats == NULL){
        printf("Memory reallocation failed\n");
        return;
    }

    (*allChats)[*numChats] = (chat_t *)malloc(sizeof(chat_t));
    if((*allChats)[*numChats] == NULL){
        printf("Memory allocation for new chat failed\n");
        return;
    }
    int ch = 0, noOfPeople = 0;
    printf("\n1)Personal Chat\n2)Group Chat\nChoice : ");
    scanf("%d",&ch);
    getchar();

    //? Getting the number of people
    switch(ch){
    case 1:
        (*allChats)[*numChats] -> noOfPeople = 2;
        break;
    case 2:
        printf("Enter the no of people in the gc : ");
        scanf("%d",&noOfPeople);
        getchar();
        while(noOfPeople < 2 && noOfPeople > 1024){
            printf("too less or too many members!\nEnter a new number : ");
            scanf("%d",&noOfPeople);
            getchar();
        }
        (*allChats)[*numChats] -> noOfPeople = noOfPeople;
        break;
    default:
        break;
    }

    //? Getting the chat name
    while(1){
        printf("Enter the ChatName : ");

        if(fgets(chatName, sizeof(chatName), stdin) != NULL){
            chatName[strcspn(chatName, "\n")] = '\0';

            if(strlen(chatName) <= 50){
                (*allChats)[*numChats] -> chatName = (char *)malloc(strlen(chatName) + 1);
                if((*allChats)[*numChats] -> chatName == NULL){
                    printf("Memory allocation for chat name failed\n");
                    free((*allChats)[*numChats]);
                    return;
                }
                strcpy((*allChats)[*numChats] -> chatName, chatName);
                break;
            }
            else{
                printf("Chat name too long!\n");
            }
        }
        else{
            printf("Enter valid name\n");
            clearerr(stdin);
        }
    }
    (*numChats)++;
}

void appendMessage(chat_t *chat, message_t *newMessage){
    if(chat -> noOfMessages == MAXMESSAGES){
        printf("No more messages can be sent in this chat!");
        return;
    }
    int hash = getHash(newMessage -> text);
    // printf("\n%d",hash);
    if(chat -> allMessages[hash] == NULL){
        chat -> allMessages[hash] = newMessage;
        chat -> noOfMessages++;
    }
    else{
        message_t *curr = chat -> allMessages[hash];
        while(curr -> link != NULL){
            curr = curr -> link;
        }
        curr -> link = newMessage;
        chat -> noOfMessages++;
    }
}

message_t *createMessage(int message_id, char *text, int hr, int mins, int sec){
    message_t *newMessage = (message_t *)malloc(sizeof(message_t));
    if(newMessage == NULL){
        printf("Memory allocation failed");
        exit(1);
    }
    newMessage  -> message_id = message_id;
    newMessage  -> text = strdup(text);
    newMessage  -> timesent.hr = hr;
    newMessage  -> timesent.mins = mins;
    newMessage  -> timesent.sec = sec;
    newMessage  -> link = NULL;
    return newMessage;
}

void searchMessage(chat_t *selectedChat, char *message){
    int Hash = getHash(message);
    if(selectedChat -> allMessages[Hash] == NULL){
        printf("Message doesnt exist!\n");
    }
    else if(strcmp(selectedChat -> allMessages[Hash] -> text, message) == 0){
        printf("Message ID: %d, Time: %02d:%02d:%02d, Message: %s\n",
                    selectedChat -> allMessages[Hash] -> message_id,
                    selectedChat -> allMessages[Hash] -> timesent.hr,
                    selectedChat -> allMessages[Hash] ->  timesent.mins,
                    selectedChat -> allMessages[Hash] -> timesent.sec,
                    selectedChat -> allMessages[Hash] -> text);
    }
    else{
        message_t *curr = selectedChat -> allMessages[Hash];
        while(curr != NULL && strcmp(curr -> text, message) != 0){
            curr = curr -> link;
        }
        if(curr != NULL && strcmp(curr -> text, message) == 0){
            printf("Message ID: %d, Time: %02d:%02d:%02d, Message: %s\n",
                    curr -> message_id,
                    curr -> timesent.hr,
                    curr ->  timesent.mins,
                    curr -> timesent.sec,
                    curr -> text);
        }
        else{
            printf("Message doesnt exist!\n");
        }
    }
}

void deleteMessage(chat_t *selectedChat, char *message){
    int Hash = getHash(message);
    message_t *curr = selectedChat -> allMessages[Hash];
    message_t *prev = NULL;

    while(curr != NULL && strcmp(curr -> text, message) != 0){
        prev = curr;
        curr = curr -> link;
    }
    if(curr == NULL){
        printf("Message doesn't exist!\n");
    } 
    else{
        if(prev == NULL){
            selectedChat -> allMessages[Hash] = curr -> link;
        } 
        else{
            prev -> link = curr -> link;
        }

        free(curr -> text);
        free(curr);

        selectedChat -> noOfMessages--;
        printf("Message Deleted!\n");
    }
}


unsigned long getHash(const char *str){ 
    // DJB2 Algorithm for getting a hash no. from a string
    unsigned long hash = 5381;
    int c;

    while((c = *str++)){
        hash = (hash * 33) + c;
    }

    return hash % MAXMESSAGES;
}
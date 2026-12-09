/*
* Dylan McKinney
* CPE2600-121
* TCP banking client, asks the user for account and commands
* client.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "common.h"

int client_init(void);
int get_account(void);

int main(void)
{
    int sock, account, n;
    char command[100], request[MAX], reply[MAX];

    sock = client_init();
    if (sock < 0)
    {
        return 1;
    }

    // get the account number
    account = get_account();
    if (account < 0)
    {
        printf("Invalid account number\n");
        close(sock);
        return 1;
    }

    while (1)
    {
        printf("Enter command (withdraw <amount>, deposit <amount>, balance, switch, exit): ");
        if (fgets(command, 100, stdin) == NULL)
        {
            // end of input, tell the server we are done
            strcpy(command, "exit");
        }
        command[strcspn(command, "\n")] = 0;   // remove the \n

        // switch is handled here in the client, the server is not involved
        if (strcmp(command, "switch") == 0)
        {
            n = get_account();
            if (n < 0)
            {
                printf("Invalid account number, staying on account %d\n", account);
            }
            else
            {
                account = n;
            }
            continue;
        }

        // put the account number in front of the command
        memset(request, 0, MAX);
        snprintf(request, MAX, "%d %s", account, command);
        write(sock, request, MAX);

        memset(reply, 0, MAX);
        n = read(sock, reply, MAX);
        if (n <= 0)
        {
            printf("Server closed the connection\n");
            break;
        }
        printf("Server response: %s\n", reply);

        if (strcmp(command, "exit") == 0)
        {
            break;
        }
    }

    close(sock);
    return 0;
}

// asks the user for an account number, returns -1 if it is not valid
int get_account(void)
{
    char line[MAX];
    int account;

    printf("Enter account number: ");
    if (fgets(line, MAX, stdin) == NULL || sscanf(line, "%d", &account) != 1 || account < 0)
    {
        return -1;
    }
    return account;
}

int client_init(void)
{
    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0)
    {
        printf("socket call failed\n");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
    server_addr.sin_port = htons(SERVER_PORT);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("connect failed, is the server running?\n");
        close(sock);
        return -1;
    }

    return sock;
}
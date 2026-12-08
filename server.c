/*
* Dylan McKinney
* CPE2600-121
* TCP banking server, handles requests from the client and logs them
* server.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "common.h"
#include "bank.h"
#include "logger.h"

int server_init(void);
int process_request(char *request, char *reply);

int main(void)
{
    int mysock, csock, n;
    int done = 0;
    struct sockaddr_in client_addr;
    socklen_t len;
    char request[MAX], reply[MAX];

    mysock = server_init();
    if (mysock < 0)
    {
        return 1;
    }
    printf("Server listening on port %d\n", SERVER_PORT);

    while (!done)
    {
        len = sizeof(client_addr);
        csock = accept(mysock, (struct sockaddr *)&client_addr, &len);
        if (csock < 0)
        {
            printf("server accept error\n");
            continue;
        }
        printf("Accepted connection\n");

        while (1)
        {
            memset(request, 0, MAX);
            n = read(csock, request, MAX);
            if (n <= 0)
            {
                // client closed the connection without saying exit
                printf("Client disconnected, waiting for a new client\n");
                break;
            }

            // do the transaction and send back the answer
            memset(reply, 0, MAX);
            done = process_request(request, reply);
            write(csock, reply, MAX);

            if (done)
            {
                break;
            }
        }
        close(csock);
    }

    close(mysock);
    printf("Server shutting down\n");
    return 0;
}

int server_init(void)
{
    int sock, option = 1;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0)
    {
        printf("socket call failed\n");
        return -1;
    }

    // lets us restart the server right away without waiting for the port
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("bind failed\n");
        close(sock);
        return -1;
    }

    listen(sock, 5);
    return sock;
}

// request looks like "123 withdraw 100"
// fills in reply, returns 1 if the client said exit, otherwise 0
int process_request(char *request, char *reply)
{
    int account, index, count;
    char command[32];
    double amount = 0;
    double balance;

    count = sscanf(request, "%d %31s %lf", &account, command, &amount);
    if (count < 2)
    {
        snprintf(reply, MAX, "Invalid request");
        return 0;
    }

    if (strcmp(command, "exit") == 0)
    {
        snprintf(reply, MAX, "Goodbye");
        return 1;
    }

    index = bank_find_account(account);
    if (index < 0)
    {
        snprintf(reply, MAX, "Bank is full, cannot open account %d", account);
        return 0;
    }

    if (strcmp(command, "balance") == 0)
    {
        balance = bank_get_balance(index);
        snprintf(reply, MAX, "Current balance: $%.2f", balance);
        log_transaction(account, "balance", 0, 1, balance);
    }
    else if (strcmp(command, "withdraw") == 0 || strcmp(command, "deposit") == 0)
    {
        if (count < 3 || amount <= 0)
        {
            snprintf(reply, MAX, "Invalid amount, use: %s <amount>", command);
            return 0;
        }

        if (strcmp(command, "withdraw") == 0)
        {
            if (bank_withdraw(index, amount))
            {
                balance = bank_get_balance(index);
                snprintf(reply, MAX, "Withdrawal of $%.2f successful. New balance: $%.2f",
                         amount, balance);
                log_transaction(account, "withdraw", amount, 1, balance);
            }
            else
            {
                balance = bank_get_balance(index);
                snprintf(reply, MAX, "Withdrawal of $%.2f failed, insufficient funds. Balance: $%.2f",
                         amount, balance);
                log_transaction(account, "withdraw", amount, 0, balance);
            }
        }
        else
        {
            bank_deposit(index, amount);
            balance = bank_get_balance(index);
            snprintf(reply, MAX, "Deposit of $%.2f successful. New balance: $%.2f",
                     amount, balance);
            log_transaction(account, "deposit", amount, 1, balance);
        }
    }
    else
    {
        snprintf(reply, MAX, "Unknown command: %s", command);
    }

    return 0;
}
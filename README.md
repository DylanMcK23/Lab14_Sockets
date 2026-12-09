# Lab 14 - Networking Banking Application

CPE2600-121 - Dylan McKinney

A client/server banking program that uses TCP sockets. The client asks the user for an
account number and commands. The server does the transaction, keeps a running balance
for each account, and writes every transaction to `transactions.log`.

## Files
- `client.c` - client program, prompts the user and talks to the server
- `server.c` - server program, accepts the client and processes requests
- `bank.c / bank.h` - stores the accounts and does deposit / withdraw / balance
- `logger.c / logger.h` - writes transactions to the log file
- `common.h` - port, IP address, and message size used by both programs
- `Makefile` - builds `Server` and `Client`

## Build
    make

## Run
Open two terminals in the Lab14 folder.

Terminal 1 (start the server first):

    ./Server

Terminal 2:

    ./Client

## Commands
- `withdraw <amount>` - take money out if there are enough funds
- `deposit <amount>` - put money in
- `balance` - show the current balance
- `switch` - change to a different account without ending the program
- `exit` - ends both the client and the server

New accounts start with $1000.00. The server uses port 8080 and the client connects
to 127.0.0.1 (loopback). Change `SERVER_IP` in `common.h` to connect to another computer.

## Log
Each transaction in `transactions.log` has a date/time stamp, the account number,
the action, the amount, and the ending balance. Failed withdrawals are logged too.
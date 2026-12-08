/*
* Dylan McKinney
* CPE2600-121
* Account storage and transaction functions for the bank server
* bank.h
*/

#ifndef BANK_H
#define BANK_H

#define MAX_ACCOUNTS 100
#define START_BALANCE 1000.00   // every new account starts with this much

// Returns the index of the account, creates it if it is new, -1 if the bank is full
int bank_find_account(int account_number);

// Returns 1 if the deposit worked, 0 if not
int bank_deposit(int index, double amount);

// Returns 1 if the withdrawal worked, 0 if not enough funds
int bank_withdraw(int index, double amount);

// Returns the current balance of the account
double bank_get_balance(int index);

#endif
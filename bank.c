/*
* Dylan McKinney
* CPE2600-121
* Account storage and transaction functions for the bank server
* bank.c
*/

#include <stdio.h>
#include "bank.h"

static int account_numbers[MAX_ACCOUNTS];
static double balances[MAX_ACCOUNTS];
static int num_accounts = 0;

int bank_find_account(int account_number)
{
    int i;

    // look for the account in the list
    for (i = 0; i < num_accounts; i++)
    {
        if (account_numbers[i] == account_number)
        {
            return i;
        }
    }

    // not found so make a new account if there is room
    if (num_accounts >= MAX_ACCOUNTS)
    {
        return -1;
    }
    account_numbers[num_accounts] = account_number;
    balances[num_accounts] = START_BALANCE;
    num_accounts++;
    return num_accounts - 1;
}

int bank_deposit(int index, double amount)
{
    if (amount <= 0)
    {
        return 0;
    }
    balances[index] = balances[index] + amount;
    return 1;
}

int bank_withdraw(int index, double amount)
{
    // cannot withdraw zero, negative, or more than the balance
    if (amount <= 0 || amount > balances[index])
    {
        return 0;
    }
    balances[index] = balances[index] - amount;
    return 1;
}

double bank_get_balance(int index)
{
    return balances[index];
}
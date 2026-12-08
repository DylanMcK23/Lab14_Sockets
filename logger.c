/*
* Dylan McKinney
* CPE2600-121
* Writes bank transactions to the log file
* logger.c
*/

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "logger.h"

void log_transaction(int account, const char *action, double amount,
                     int success, double balance)
{
    FILE *fp;
    time_t now;

    // append so old transactions are kept
    fp = fopen(LOG_FILE, "a");
    if (fp == NULL)
    {
        printf("could not open log file\n");
        return;
    }

    // ctime() already puts a newline at the end of the date string
    now = time(NULL);
    fprintf(fp, "%s", ctime(&now));

    if (strcmp(action, "withdraw") == 0)
    {
        if (success)
        {
            fprintf(fp, " - Account: %d - Withdrawal of $%.2f successful. New balance: $%.2f\n",
                    account, amount, balance);
        }
        else
        {
            fprintf(fp, " - Account: %d - Withdrawal of $%.2f failed (insufficient funds). Balance: $%.2f\n",
                    account, amount, balance);
        }
    }
    else if (strcmp(action, "deposit") == 0)
    {
        fprintf(fp, " - Account: %d - Deposit of $%.2f successful. New balance: $%.2f\n",
                account, amount, balance);
    }
    else
    {
        fprintf(fp, " - Account: %d - Balance inquiry. Current balance: $%.2f\n",
                account, balance);
    }

    fclose(fp);
}
/*
* Dylan McKinney
* CPE2600-121
* Writes bank transactions to the log file
* logger.h
*/

#ifndef LOGGER_H
#define LOGGER_H

#define LOG_FILE "transactions.log"

// action is "withdraw", "deposit", or "balance"
// success is 1 if the transaction was accepted, 0 if not
// balance is the balance of the account after the transaction
void log_transaction(int account, const char *action, double amount,
                     int success, double balance);

#endif
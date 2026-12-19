#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include "client.h"

typedef struct BankAccount BankAccount;

struct BankAccount {
    int account_number;
    double balance;
    Client *owner;

    void (*deposit)(BankAccount *self, double amount);
    int  (*withdraw)(BankAccount *self, double amount);
    void (*print_info)(const BankAccount *self);
    void (*destroy)(BankAccount *self);
};

BankAccount* BankAccount_create(int account_number, Client *owner, double initial_balance);

#endif

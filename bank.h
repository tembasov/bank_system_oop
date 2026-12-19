#ifndef BANK_H
#define BANK_H

#include "bank_account.h"

typedef struct Bank Bank;

struct Bank {
    char *bank_name;
    BankAccount **accounts;
    int count;
    int capacity;

    void (*add_account)(Bank *self, BankAccount *acc);
    void (*transfer)(Bank *self, int from_acc_num, int to_acc_num, double amount);
    void (*print_all)(const Bank *self);
    void (*destroy)(Bank *self);
};

Bank* Bank_create(const char *bank_name, int max_accounts);

#endif

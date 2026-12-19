#include "bank_account.h"
#include <stdio.h>
#include <stdlib.h>

static void deposit_impl(BankAccount *self, double amount) {
    if (!self || amount <= 0) return;
    self->balance += amount;
}

static int withdraw_impl(BankAccount *self, double amount) {
    if (!self || amount <= 0 || self->balance < amount) return 0;
    self->balance -= amount;
    return 1;
}

static void print_info_impl(const BankAccount *self) {
    if (!self) return;
    printf("Счет #%d | Баланс: %.2f руб. | Владелец -> ", self->account_number, self->balance);
    if (self->owner) {
        self->owner->print_info(self->owner);
    }
}

static void destroy_impl(BankAccount *self) {
    free(self);
}

BankAccount* BankAccount_create(int account_number, Client *owner, double initial_balance) {
    BankAccount *acc = (BankAccount*)malloc(sizeof(BankAccount));
    if (!acc) return NULL;

    acc->account_number = account_number;
    acc->owner = owner;
    acc->balance = (initial_balance >= 0) ? initial_balance : 0.0;

    acc->deposit = deposit_impl;
    acc->withdraw = withdraw_impl;
    acc->print_info = print_info_impl;
    acc->destroy = destroy_impl;
    return acc;
}

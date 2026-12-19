#include "bank.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void add_account_impl(Bank *self, BankAccount *acc) {
    if (!self || !acc || self->count >= self->capacity) return;
    self->accounts[self->count++] = acc;
}

static BankAccount* find_account(const Bank *self, int acc_num) {
    for (int i = 0; i < self->count; i++) {
        if (self->accounts[i]->account_number == acc_num) {
            return self->accounts[i];
        }
    }
    return NULL;
}

static void transfer_impl(Bank *self, int from_acc_num, int to_acc_num, double amount) {
    BankAccount *from = find_account(self, from_acc_num);
    BankAccount *to = find_account(self, to_acc_num);

    if (!from || !to) {
        printf("[Банк %s] Ошибка: один из счетов не найден.\n", self->bank_name);
        return;
    }

    double fee = (from->owner && from->owner->is_vip) ? 0.0 : amount * 0.05;
    double total_deduct = amount + fee;

    printf("\n[Банк %s] Перевод %.2f руб. (комиссия %.2f руб.) со счета #%d на #%d...\n",
           self->bank_name, amount, fee, from_acc_num, to_acc_num);

    if (from->withdraw(from, total_deduct)) {
        to->deposit(to, amount);
        printf("[Банк %s] Перевод успешно выполнен!\n", self->bank_name);
    } else {
        printf("[Банк %s] Ошибка: недостаточно средств с учетом комиссии.\n", self->bank_name);
    }
}

static void print_all_impl(const Bank *self) {
    printf("\n=== Отчет банка \"%s\" ===\n", self->bank_name);
    for (int i = 0; i < self->count; i++) {
        self->accounts[i]->print_info(self->accounts[i]);
    }
    printf("==============================\n");
}

static void destroy_impl(Bank *self) {
    if (!self) return;
    free(self->bank_name);
    free(self->accounts);
    free(self);
}

Bank* Bank_create(const char *bank_name, int max_accounts) {
    Bank *bank = (Bank*)malloc(sizeof(Bank));
    if (!bank) return NULL;

    bank->bank_name = (char*)malloc(strlen(bank_name) + 1);
    if (bank->bank_name) strcpy(bank->bank_name, bank_name);

    bank->accounts = (BankAccount**)malloc(sizeof(BankAccount*) * max_accounts);
    bank->count = 0;
    bank->capacity = max_accounts;

    bank->add_account = add_account_impl;
    bank->transfer = transfer_impl;
    bank->print_all = print_all_impl;
    bank->destroy = destroy_impl;
    return bank;
}

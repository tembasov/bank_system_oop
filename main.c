#include <stdio.h>
#include <stdlib.h>
#include "client.h"
#include "bank_account.h"
#include "bank.h"

#define MAX_ITEMS 50

int main() {
    Bank *bank = Bank_create("Учебный Банк", MAX_ITEMS);
    if (!bank) {
        printf("Ошибка создания банка!\n");
        return 1;
    }

    Client *clients[MAX_ITEMS];
    int clients_count = 0;

    BankAccount *accounts[MAX_ITEMS];
    int accounts_count = 0;

    int command = 0;

    while (1) {
        printf("\n=== МЕНЮ БАНКОВСКОЙ СИСТЕМЫ ===\n");
        printf("1. Зарегистрировать нового клиента (класс Client)\n");
        printf("2. Открыть счет клиенту (класс BankAccount)\n");
        printf("3. Пополнить счет\n");
        printf("4. Снять деньги со счета\n");
        printf("5. Перевести деньги между счетами (взаимодействие 3 классов)\n");
        printf("6. Показать все счета в банке (класс Bank)\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");

        if (scanf("%d", &command) != 1) {
            while (getchar() != '\n'); 
            printf("[!] Введите число от 0 до 6.\n");
            continue;
        }

        if (command == 0) {
            break;
        }

        switch (command) {
                        case 1: {
                if (clients_count >= MAX_ITEMS) {
                    printf("[!] Достигнут лимит клиентов.\n");
                    break;
                }
                int is_vip;
                char name[100];

                printf("Введите имя клиента (без пробелов): ");
                scanf("%99s", name);
                printf("Статус VIP? (1 - да, 0 - нет): ");
                scanf("%d", &is_vip);

                Client *new_client = Client_create(name, is_vip);
                if (new_client) {
                    clients[clients_count++] = new_client;
                    printf("[+] Клиент успешно создан!\n");
                    new_client->print_info(new_client);
                }
                break;
            }


            case 2: {
                if (clients_count == 0) {
                    printf("[!] Сначала создайте хотя бы одного клиента (пункт 1)!\n");
                    break;
                }
                if (accounts_count >= MAX_ITEMS) {
                    printf("[!] Достигнут лимит счетов.\n");
                    break;
                }

                int client_id, acc_num;
                double balance;

                printf("Доступные клиенты:\n");
                for (int i = 0; i < clients_count; i++) {
                    clients[i]->print_info(clients[i]);
                }

                printf("Введите ID клиента-владельца: ");
                scanf("%d", &client_id);

                Client *found_client = NULL;
                for (int i = 0; i < clients_count; i++) {
                    if (clients[i]->id == client_id) {
                        found_client = clients[i];
                        break;
                    }
                }

                if (!found_client) {
                    printf("[!] Клиент с ID %d не найден.\n", client_id);
                    break;
                }

                printf("Введите номер нового счета: ");
                scanf("%d", &acc_num);
                printf("Введите начальный баланс: ");
                scanf("%lf", &balance);

                BankAccount *new_acc = BankAccount_create(acc_num, found_client, balance);
                if (new_acc) {
                    accounts[accounts_count++] = new_acc;
                    bank->add_account(bank, new_acc);
                    printf("[+] Счет #%d открыт и привязан к клиенту %s!\n", acc_num, found_client->name);
                }
                break;
            }

            case 3: {
                int acc_num;
                double amount;
                printf("Введите номер счета: ");
                scanf("%d", &acc_num);
                printf("Введите сумму пополнения: ");
                scanf("%lf", &amount);

                int found = 0;
                for (int i = 0; i < accounts_count; i++) {
                    if (accounts[i]->account_number == acc_num) {
                        accounts[i]->deposit(accounts[i], amount);
                        printf("[+] Баланс обновлен. Текущий баланс: %.2f\n", accounts[i]->balance);
                        found = 1;
                        break;
                    }
                }
                if (!found) printf("[!] Счет #%d не найден.\n", acc_num);
                break;
            }

            case 4: {
                int acc_num;
                double amount;
                printf("Введите номер счета: ");
                scanf("%d", &acc_num);
                printf("Введите сумму снятия: ");
                scanf("%lf", &amount);

                int found = 0;
                for (int i = 0; i < accounts_count; i++) {
                    if (accounts[i]->account_number == acc_num) {
                        if (accounts[i]->withdraw(accounts[i], amount)) {
                            printf("[-] Снятие выполнено. Остаток: %.2f\n", accounts[i]->balance);
                        } else {
                            printf("[!] Ошибка: недостаточно средств или неверная сумма.\n");
                        }
                        found = 1;
                        break;
                    }
                }
                if (!found) printf("[!] Счет #%d не найден.\n", acc_num);
                break;
            }

            case 5: {
                int from_acc, to_acc;
                double amount;
                printf("Введите номер счета отправителя: ");
                scanf("%d", &from_acc);
                printf("Введите номер счета получателя: ");
                scanf("%d", &to_acc);
                printf("Введите сумму перевода: ");
                scanf("%lf", &amount);

                bank->transfer(bank, from_acc, to_acc, amount);
                break;
            }

            case 6: {
                bank->print_all(bank);
                break;
            }

            default:
                printf("[!] Неизвестная команда.\n");
        }
    }

    bank->destroy(bank);
    for (int i = 0; i < accounts_count; i++) {
        accounts[i]->destroy(accounts[i]);
    }
    for (int i = 0; i < clients_count; i++) {
        clients[i]->destroy(clients[i]);
    }

    printf("Работа завершена. Вся динамическая память успешно очищена.\n");
    return 0;
}

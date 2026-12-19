#include "client.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int next_client_id = 1;

static void print_info_impl(const Client *self) {
    if (!self) return;
    printf("Клиент #%d: %s [%s]\n", 
           self->id, 
           self->name, 
           self->is_vip ? "VIP" : "Стандарт");
}

static void destroy_impl(Client *self) {
    if (!self) return;
    free(self->name);
    free(self);
}

Client* Client_create(const char *name, int is_vip) {
    Client *client = (Client*)malloc(sizeof(Client));
    if (!client) return NULL;

    client->id = next_client_id++;
    client->is_vip = is_vip;
    
    client->name = (char*)malloc(strlen(name) + 1);
    if (client->name) strcpy(client->name, name);

    client->print_info = print_info_impl;
    client->destroy = destroy_impl;
    return client;
}

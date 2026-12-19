#ifndef CLIENT_H
#define CLIENT_H

typedef struct Client Client;

struct Client {
    int id;
    char *name;
    int is_vip;

    void (*print_info)(const Client *self);
    void (*destroy)(Client *self);
};

Client* Client_create(const char *name, int is_vip);

#endif

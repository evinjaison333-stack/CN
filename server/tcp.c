#include<stdio.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>

int main() {
    char b[100], i[20];
    int s, c, p, k;
    struct sockaddr_in a = {0};

    printf("IP Port: ");
    scanf("%s%d", i, &p);
    getchar();

    s = socket(AF_INET, SOCK_STREAM, 0);

    a.sin_family = AF_INET;
    a.sin_port = htons(p);
    a.sin_addr.s_addr = inet_addr(i);

    bind(s, (struct sockaddr*)&a, sizeof(a));
    listen(s, 5);

    c = accept(s, 0, 0);

    while ((k = recv(c, b, 99, 0)) > 0) {
        b[k] = 0;

        printf("C: %s", b);

        if (!strncmp(b, "exit", 4))
            break;

        printf("S: ");
        fgets(b, 100, stdin);

        send(c, b, strlen(b), 0);

        if (!strncmp(b, "exit", 4))
            break;
    }

    close(c);
    close(s);

    return 0;
}
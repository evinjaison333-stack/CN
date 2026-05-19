#include<stdio.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>

int main() {
    char b[100], i[20];
    int s, p, k;
    struct sockaddr_in a = {0};

    printf("IP Port: ");
    scanf("%s%d", i, &p);
    getchar();

    s = socket(AF_INET, SOCK_STREAM, 0);

    a.sin_family = AF_INET;
    a.sin_port = htons(p);
    a.sin_addr.s_addr = inet_addr(i);

    connect(s, (struct sockaddr*)&a, sizeof(a));

    while (1) {
        printf("C: ");
        fgets(b, 100, stdin);

        send(s, b, strlen(b), 0);

        if (!strncmp(b, "exit", 4))
            break;

        if ((k = recv(s, b, 99, 0)) <= 0)
            break;

        b[k] = 0;

        printf("S: %s", b);

        if (!strncmp(b, "exit", 4))
            break;
    }

    close(s);

    return 0;
}
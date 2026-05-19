#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    char b[100], i[20];
    int s, p, k;

    struct sockaddr_in a = {0};

    printf("IP Port: ");
    scanf("%s%d", i, &p);
    getchar();

    // Create UDP socket
    s = socket(AF_INET, SOCK_DGRAM, 0);

    // Configure server address
    a.sin_family = AF_INET;
    a.sin_port = htons(p);
    a.sin_addr.s_addr = inet_addr(i);

    // Communication loop
    while (1) {

        printf("C: ");
        fgets(b, 100, stdin);

        sendto(s, b, strlen(b), 0,(struct sockaddr*)&a, sizeof(a));

        // Exit if client sends "exit"
        if (!strncmp(b, "exit", 4))
            break;

        k = recvfrom(s, b, 99, 0, 0, 0);

        b[k] = 0;

        printf("S: %s", b);

        // Exit if server sends "exit"
        if (!strncmp(b, "exit", 4))
            break;
    }

    close(s);

    return 0;
}
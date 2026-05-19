#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    char b[100], i[20];
    int s, p, k;

    struct sockaddr_in a = {0}, c;
    socklen_t l = sizeof(c);

    printf("Port: ");
    scanf("%d", &p);
    getchar();

    // Create UDP socket
    s = socket(AF_INET, SOCK_DGRAM, 0);

    // Configure server address
    a.sin_family = AF_INET;
    a.sin_port = htons(p);
    a.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to IP and port
    bind(s, (struct sockaddr*)&a, sizeof(a));

    // Communication loop
    while ((k = recvfrom(s, b, 99, 0,(struct sockaddr*)&c, &l)) > 0) {

        b[k] = 0;

        printf("C: %s", b);

        // Exit if client sends "exit"
        if (!strncmp(b, "exit", 4))
            break;

        printf("S: ");
        fgets(b, 100, stdin);

        sendto(s, b, strlen(b), 0,(struct sockaddr*)&c, l);

        // Exit if server sends "exit"
        if (!strncmp(b, "exit", 4))
            break;
    }

    close(s);

    return 0;
}
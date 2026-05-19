#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/stat.h>

int main() {
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {AF_INET, htons(8088), {0}};
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(client_sock, (struct sockaddr*)&addr, sizeof(addr));

    char cmd[10], filename[256], header[256], buffer[4096];

    while (1) {
        printf("ftp> ");
        scanf("%s", cmd);

        if (strcmp(cmd, "get") == 0) {
            scanf("%s", filename);
            
            // Send fixed 256-byte command block
            sprintf(header, "GET %s 0", filename);
            send(client_sock, header, 256, 0);

            // Wait for server's OK response to get file size
            recv(client_sock, header, 256, MSG_WAITALL);
            long file_size;
            sscanf(header, "OK %ld", &file_size);

            int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0666);
            int bytes_recv;
            while (file_size > 0 && (bytes_recv = recv(client_sock, buffer, file_size > 4096 ? 4096 : file_size, 0)) > 0) {
                write(fd, buffer, bytes_recv);
                file_size -= bytes_recv;
            }
            close(fd);
            printf("Downloaded.\n");
        }
        else if (strcmp(cmd, "list") == 0) {
    // 1. Send the standard 256-byte command
            sprintf(header, "LIST empty 0");
            send(client_sock, header, 256, 0);

            // 2. Wait for server's OK response to get the string size
            recv(client_sock, header, 256, MSG_WAITALL);
            long list_size;
            sscanf(header, "OK %ld", &list_size);

            // 3. Receive and print the whole list in one shot
            recv(client_sock, buffer, list_size, 0);
            buffer[list_size] = '\0'; // Null-terminate so printf doesn't print garbage
            printf("Files on server:\n%s", buffer);
        } 
        else if (strcmp(cmd, "put") == 0) {
            scanf("%s", filename);
            struct stat st;
            stat(filename, &st);

            sprintf(header, "PUT %s %ld", filename, st.st_size);
            send(client_sock, header, 256, 0);

            int fd = open(filename, O_RDONLY);
            int bytes_read;
            while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
                send(client_sock, buffer, bytes_read, 0); // Stream file to server
            }
            close(fd);
            printf("Uploaded.\n");
        } 
        else if (strcmp(cmd, "quit") == 0) {
            sprintf(header, "QUIT empty 0");
            send(client_sock, header, 256, 0);
            break;
        }
    }
    close(client_sock);
    return 0;
}
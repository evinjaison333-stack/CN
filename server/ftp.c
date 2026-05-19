#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>
int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {AF_INET, htons(8088), {INADDR_ANY}};
    
    bind(server_sock, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_sock, 5); // Start listening for connections

    while (1) {
        // Iterative server: handle one client completely before moving to the next
        int client_sock = accept(server_sock, NULL, NULL);
        char header[256], buffer[4096];

        // MSG_WAITALL forces exactly 256 bytes to be read, keeping the file data stream clean
        while (recv(client_sock, header, sizeof(header), MSG_WAITALL) > 0) {
            char cmd[10], filename[256];
            long file_size = 0;
            sscanf(header, "%s %s %ld", cmd, filename, &file_size);

            if (strcmp(cmd, "GET") == 0) {
                struct stat st;
                stat(filename, &st);
                
                // Send a fixed-size header back so the client knows the file size
                sprintf(header, "OK %ld", st.st_size);
                send(client_sock, header, 256, 0);

                int fd = open(filename, O_RDONLY);
                int bytes_read;
                while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
                    send(client_sock, buffer, bytes_read, 0); // Stream file to client
                }
                close(fd);
            }
            else if (strcmp(cmd, "LIST") == 0) {
                DIR *d = opendir(".");
                struct dirent *dir;
                char list_buf[4096] = ""; // Buffer to hold all filenames

                // Read directory and append filenames to our string
                while ((dir = readdir(d)) != NULL) {
                if (dir->d_type == DT_REG) { // Only grab regular files
                    strcat(list_buf, dir->d_name);
                    strcat(list_buf, "\n");
                }
                }
                closedir(d);

                // Reuse our GET logic: Send the size of the string first!
                sprintf(header, "OK %ld", strlen(list_buf));
                send(client_sock, header, 256, 0);

                // Send the actual text block
                send(client_sock, list_buf, strlen(list_buf), 0);
            }
            else if (strcmp(cmd, "PUT") == 0) {
                int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0666);
                int bytes_recv;
                
                // Only read up to 'file_size' to avoid blocking or reading the next command
                while (file_size > 0 && (bytes_recv = recv(client_sock, buffer, file_size > 4096 ? 4096 : file_size, 0)) > 0) {
                    write(fd, buffer, bytes_recv);
                    file_size -= bytes_recv;
                }
                close(fd);
            } 
            else if (strcmp(cmd, "QUIT") == 0) {
                break;
            }
        }
        close(client_sock);
    }
    return 0;
}
/*
 * Author: Pham Ngoc Duc
 * Class: 23JIT
 * School: VKU
 * ID: 23IT059
 *
 * IPC using UNIX Domain Socket - SERVER
 * -------------------------------------
 * - Runs continuously
 * - Accepts connections from multiple clients
 * - Reads messages from clients
 * - Logs each message and client PID into output.txt
 * - Terminates when receives "E"
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "ipc_socket_demo"
#define OUTPUT_FILE "output.txt"
#define BUFFER_SIZE 256

// Function declarations
void log_start();
void log_end();
void write_to_output(pid_t client_pid, const char *msg);

int main() {
    log_start();

    int server_fd, client_fd;
    struct sockaddr_un addr;
    char buffer[BUFFER_SIZE];

    // 1️⃣ Tạo socket
    if ((server_fd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("socket error");
        exit(EXIT_FAILURE);
    }

    // 2️⃣ Xóa file socket cũ (nếu có)
    unlink(SOCKET_PATH);

    // 3️⃣ Gán địa chỉ socket
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    // 4️⃣ Gắn socket với đường dẫn
    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("bind error");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 5️⃣ Lắng nghe kết nối từ client
    if (listen(server_fd, 5) == -1) {
        perror("listen error");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("=== SERVER is running. Waiting for clients... ===\n");

    // 6️⃣ Vòng lặp chính
    while (1) {
        // Chấp nhận kết nối client
        client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("accept error");
            continue;
        }

        // Nhận PID của client trước (gửi từ client)
        pid_t client_pid;
        if (read(client_fd, &client_pid, sizeof(pid_t)) != sizeof(pid_t)) {
            perror("read PID error");
            close(client_fd);
            continue;
        }

        // Nhận dữ liệu thực tế
        int bytes = read(client_fd, buffer, sizeof(buffer) - 1);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            printf("[Client %d] Message: %s\n", client_pid, buffer);
            write_to_output(client_pid, buffer);

            // Nếu nhận 'E' thì thoát
            if (strcmp(buffer, "E") == 0) {
                printf("End signal received. Shutting down server...\n");
                close(client_fd);
                break;
            }
        }

        close(client_fd);
    }

    close(server_fd);
    unlink(SOCKET_PATH);
    log_end();
    return 0;
}

// ---------------- Helper Functions ----------------

void log_start() {
    printf("=== SERVER STARTED ===\n");
}

void log_end() {
    printf("=== SERVER ENDED ===\n");
}

void write_to_output(pid_t client_pid, const char *msg) {
    FILE *f = fopen(OUTPUT_FILE, "a");
    if (!f) {
        perror("Failed to open output.txt");
        return;
    }
    fprintf(f, "Client PID: %d | Message: %s\n", client_pid, msg);
    fclose(f);
}


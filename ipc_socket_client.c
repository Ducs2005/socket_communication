/*
 * Author: Pham Ngoc Duc
 * Class: 23JIT
 * School: VKU
 * ID: 23IT059
 *
 * IPC using UNIX Domain Socket - CLIENT
 * -------------------------------------
 * - Reads message from input.txt
 * - Sends its PID and message to server
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "ipc_socket_demo"
#define INPUT_FILE "input.txt"

// Function declarations
void log_start();
void log_end();
char* read_from_input();

int main() {
    log_start();

    int sock_fd;
    struct sockaddr_un addr;

    // 1️⃣ Tạo socket
    if ((sock_fd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("socket error");
        exit(EXIT_FAILURE);
    }

    // 2️⃣ Thiết lập địa chỉ server
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    // 3️⃣ Kết nối đến server
    if (connect(sock_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("connect error");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    // 4️⃣ Đọc dữ liệu từ input.txt
    char *message = read_from_input();
    if (message == NULL) {
        fprintf(stderr, "Failed to read input.txt\n");
        close(sock_fd);
        return 1;
    }

    // 5️⃣ Gửi PID và nội dung
    pid_t my_pid = getpid();
    if (write(sock_fd, &my_pid, sizeof(pid_t)) != sizeof(pid_t)) {
        perror("send PID error");
        free(message);
        close(sock_fd);
        return 1;
    }

    if (write(sock_fd, message, strlen(message)) == -1) {
        perror("send message error");
        free(message);
        close(sock_fd);
        return 1;
    }

    printf("[PID %d] Sent message: %s\n", my_pid, message);

    free(message);
    close(sock_fd);
    log_end();
    return 0;
}

// ---------------- Helper Functions ----------------

void log_start() {
    printf("=== CLIENT STARTED ===\n");
}

void log_end() {
    printf("=== CLIENT ENDED ===\n");
}

char* read_from_input() {
    FILE *f = fopen(INPUT_FILE, "r");
    if (!f) {
        perror("Failed to open input.txt");
        return NULL;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *buffer = malloc(size + 1);
    if (!buffer) {
        fclose(f);
        return NULL;
    }

    fread(buffer, 1, size, f);
    buffer[size] = '\0';
    fclose(f);
    return buffer;
}


#include <fcntl.h>    
#include <unistd.h>   
#include <sys/stat.h> 
#include <stdlib.h>   

#define BUFFER_SIZE 4096 

void print_error(const char *msg) {
    int len = 0;
    while (msg[len]) len++;
    write(STDERR_FILENO, msg, len); [cite: 41]
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_error("Usage: ./my_copy <source_file> <dest_file>\n");
        exit(1);
    }

    char *src_path = argv[1]; [cite: 22]
    char *dest_path = argv[2]; [cite: 23]

    
    int src_fd = open(src_path, O_RDONLY); [cite: 29, 66]
    if (src_fd < 0) {
        print_error("Error: Cannot open source file.\n"); [cite: 41]
        exit(1);
    }

    
    if (access(dest_path, F_OK) == 0) { [cite: 30]
        char ans;
        write(STDOUT_FILENO, "Target file exists. Overwrite? (y/n): ", 38); [cite: 35, 36]
        
        while (1) {
            read(STDIN_FILENO, &ans, 1); [cite: 37, 40]
            if (ans == 'y' || ans == 'Y') break; [cite: 38]
            if (ans == 'n' || ans == 'N') { [cite: 37]
                print_error("Copy cancelled by user.\n"); [cite: 37]
                close(src_fd); [cite: 30]
                exit(0);
            }
            
        }
    }

    
    int dest_fd = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC, 0644); [cite: 29, 67]
    if (dest_fd < 0) {
        print_error("Error: Cannot open/create destination file.\n"); [cite: 41]
        close(src_fd);
        exit(1);
    }

    
    char buffer[BUFFER_SIZE]; [cite: 43, 44]
    ssize_t bytes_read, bytes_written;

    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) { [cite: 29, 47]
        bytes_written = write(dest_fd, buffer, bytes_read); [cite: 29, 47]
        if (bytes_written != bytes_read) {
            print_error("Error during writing.\n"); [cite: 41]
            break;
        }
    }

    
    close(src_fd); [cite: 30]
    close(dest_fd); [cite: 30]

    return 0;
}

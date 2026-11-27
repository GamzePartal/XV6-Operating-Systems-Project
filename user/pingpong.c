#include "kernel/types.h"
#include "user/user.h"

int main(void)
{
    int p1[2];
    int p2[2];
    char buf; // gönderilecek ve alınacak 1 byte veriyi tutuyo

    // Create two pipes
    if (pipe(p1) < 0)
        exit(1);

    if (pipe(p2) < 0)
        exit(1);

    // Create child process
    int pid = fork();

    if (pid < 0)
    {
        exit(1);
    }
    else if (pid == 0)
    {
        // Child process
        close(p1[1]);
        close(p2[0]);

        if (read(p1[0], &buf, 1) != 1)
            exit(1);

        printf("%d: received ping\n", getpid());

        if (write(p2[1], &buf, 1) != 1)
            exit(1);

        close(p1[0]);
        close(p2[1]);

        exit(0);
    }
    else
    {
        // Parent process
        close(p1[0]);
        close(p2[1]);

        buf = 'A';  //veri gönderiyoruz

        if (write(p1[1], &buf, 1) != 1)
            exit(1);

        if (read(p2[0], &buf, 1) != 1)
            exit(1);

        printf("%d: received pong\n", getpid());

        close(p1[1]);
        close(p2[0]);

        wait(0);

        exit(0);
    }
}
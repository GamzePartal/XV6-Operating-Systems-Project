#include "kernel/types.h"
#include "user/user.h"

int main(void)
{
    // Parent process'in PID değerini fork işleminden önce saklıyoruz.
    int parent_pid = getpid();

    // Yeni bir child process oluşturuyoruz.
    int pid = fork();

    // Child process oluşturulamadıysa hata veriyoruz.
    if (pid < 0)
    {
        printf("Fork failed\n");
        exit(1);
    }

    if (pid == 0)
    {
        // Parent process'in sonlanmasını ve child process'in
        // init process'ine bağlanmasını bekliyoruz.
        for (int i = 0; i < 50 && getppid() != 1; i++)
        {
            pause(1);
        }

        // Child process'in kendi PID değerini yazdırıyoruz.
        printf("Child PID: %d\n", getpid());

        // Child process'in eski parent PID değerini gösteriyoruz.
        printf("Original parent PID: %d\n", parent_pid);

        // Parent sonlandıktan sonra child çalışmaya devam ediyor.
        for (int i = 0; i < 3; i++)
        {
            pause(10);
            printf("Child is still running...\n");
        }

        // Yeni geliştirdiğimiz getppid fonksiyonu ile
        // child process'in güncel parent PID değerini öğreniyoruz.
        int new_ppid = getppid();

        // Yeni parent PID 1 ise init process'ine bağlanmıştır.
        if (new_ppid == 1)
        {
            printf("reparented: my parent is now %d\n", new_ppid);
        }
        else
        {
            // Reparenting gerçekleşmediyse hata veriyoruz.
            printf("Reparenting failed. Current parent: %d\n", new_ppid);
            exit(1);
        }

        // Child process başarıyla sonlanıyor.
        printf("Child is finishing\n");
        exit(0);
    }
    else
    {
        // Parent process kendi bilgilerini yazdırıyor.
        printf("Parent PID: %d\n", parent_pid);
        printf("Parent is exiting...\n");

        // Bilerek wait kullanmıyoruz.
        // Parent sonlandığında child process sahipsiz kalacak.
        exit(0);
    }
}
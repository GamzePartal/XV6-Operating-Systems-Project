#include "kernel/types.h"
#include "user/user.h"

int main(void)
{
    // Ana process'in PID değerini fork işleminden önce saklıyoruz.
    int root_pid = getpid();

    // Task 2'de getppid() fonksiyonu ile gerçek değeri alacağız.
    //int root_ppid = -1;

    int root_ppid = getppid();

    // Ana process toplam iki child process oluşturacak.
    for (int i = 0; i < 2; i++)
    {
        int pid = fork();

        // Child process oluşturulamadıysa hata ver.
        if (pid < 0)
        {
            printf("Fork failed\n");
            exit(1);
        }

        // Bu blok sadece child process tarafından çalıştırılır.
        if (pid == 0)
        {
            // Child process kendi PID değerini saklar.
            int child_pid = getpid();

            // Child process kendi çocuğunu (grandchild) oluşturur.
            int grandchild = fork();

            // Grandchild oluşturulamadıysa hata ver.
            if (grandchild < 0)
            {
                printf("Fork failed\n");
                exit(1);
            }

            // Bu blok sadece grandchild tarafından çalıştırılır.
            if (grandchild == 0)
            {
                // Grandchild kendi PID ve parent PID değerlerini yazdırır.
                printf("level 2, pid %d, parent pid %d\n",
                       getpid(), child_pid);

                // Grandchild işlemini tamamlar ve sonlanır.
                exit(0);
            }

            // Child process, grandchild'ın sonlanmasını bekler.
            wait(0);

            // Grandchild bittikten sonra child kendi bilgilerini yazdırır.
            printf("level 1, pid %d, parent pid %d\n",
                   child_pid, root_pid);

            // Child process sonlanır ve for döngüsüne devam etmez.
            exit(0);
        }

        // Ana process mevcut child tamamen bitene kadar bekler.
        // Böylece iki child aynı anda terminale yazı yazmaz.
        wait(0);
    }

    // İki child da bittikten sonra ana process kendi bilgilerini yazdırır.
    printf("level 0, pid %d, parent pid %d\n",
           root_pid, root_ppid);

    // Ana process başarıyla sonlandırılır.
    exit(0);
}
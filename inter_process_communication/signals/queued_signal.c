#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void customHandler(int signum, siginfo_t *info, void *context) {
    printf("Custom handler for signal %d\n", signum);
    printf("Signal code: %d\n", info->si_code);
    printf("Signal pid : %d\n", info->si_pid);
    printf("Signal value : %d\n", info->si_value.sival_int);
    // You can access other fields of the siginfo_t structure here

    // Reset the signal to the default handler
    struct sigaction sa;
    sa.sa_handler = SIG_DFL;
    sigaction(signum, &sa, NULL);
}

int main() {
    // Set a custom handler for SIGUSR1
    struct sigaction sa;
    sa.sa_sigaction = customHandler;  // Use sa_sigaction for extended handling
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_SIGINFO;  // Enable extended handling
    sigaction(SIGUSR1, &sa, NULL);

    printf("SIGUSR1 is now handled by customHandler with extended info.\n");

    // Send SIGUSR1 with extended information
    union sigval value;
    value.sival_int = 42; // Example additional data
    printf("The pid is : %d\n", getpid());
    sigqueue(getpid(), SIGUSR1, value);

    // Wait for SIGUSR1
    while (1) {
        // Your program logic here
    }

    return 0;
}


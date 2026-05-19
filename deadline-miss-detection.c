#define _POSIX_C_SOURCE 199309L

#include <signal.h>
#include <time.h>
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

#define DEADLINE 2
#define WCET 1

timer_t timer;

struct timespec deadline = {DEADLINE, 0};
struct timespec zero = {0, 0};

struct itimerspec alarm_time, old_alarm;

struct sigevent s;

void server (timer_t *watchdog) {

    printf("Server: task started!\n");
    sleep(WCET);
    printf("Server: task completed!\n");
    
    timer_delete(*watchdog);

}

void watchdog_handler (int signum, siginfo_t *data, void *extra) {

    printf("Watchdog: server is late! DEADLINE MISS DETECTED\n");

}

void monitor() {

    pthread_attr_t attributes;
    pthread_t serve;

    sigset_t mask;
    struct sigaction sa, osa;

    sigemptyset(&mask);
    sigaddset(&mask, SIGALRM);

    sa.sa_flags = SA_SIGINFO;
    sa.sa_mask = mask;
    sa.sa_sigaction = &watchdog_handler;

    sigaction(SIGALRM, &sa, &osa);

    alarm_time.it_value = deadline;
    alarm_time.it_interval = zero;

    s.sigev_notify = SIGEV_SIGNAL;
    s.sigev_signo = SIGALRM;
    
    timer_create(CLOCK_REALTIME, &s, &timer);

    timer_settime(timer, 0, &alarm_time, &old_alarm);

    pthread_attr_init(&attributes);
    pthread_create(&serve, &attributes, (void *)server, (void *)&timer);
    
    pthread_join(serve, NULL);

}

int main() {

    monitor();
    return 0;
    
}

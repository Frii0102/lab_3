#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>
#include <latch>

using namespace std;

binary_semaphore cout_sem{1};

latch latch_a(1);
latch latch_b(1);
latch latch_c(1);
latch latch_d(1);
latch latch_e(1);
latch latch_f(1);
latch latch_g(1);
latch latch_h(1);

latch latch_main_wait(2);

const int DURATION_MULTIPLIER = 100;

void f(char name, int val) {
    this_thread::sleep_for(chrono::milliseconds(val * DURATION_MULTIPLIER));

    cout_sem.acquire();
    cout << "З набору " << name << " виконано дію " << val << ".\n";
    cout.flush();
    cout_sem.release();
}

void worker(int id) {
    switch (id) {
        case 0:
            f('a', 7);
            latch_a.count_down();

            latch_a.wait();
            f('d', 7);
            latch_d.count_down();
            break;

        case 1:
            f('b', 8);
            latch_b.count_down();

            latch_b.wait();
            latch_c.wait();
            f('f', 8);
            latch_f.count_down();
            break;

        case 2:
            f('c', 6);
            latch_c.count_down();

            latch_c.wait();
            f('g', 6);
            latch_g.count_down();
            break;

        case 3:
            latch_a.wait();
            f('e', 6);
            latch_e.count_down();

            latch_d.wait();
            latch_f.wait();
            f('h', 4);
            latch_h.count_down();

            latch_h.wait();
            f('i', 5);
            latch_main_wait.count_down();

            latch_e.wait();
            latch_g.wait();
            latch_h.wait();
            f('j', 5);
            latch_main_wait.count_down();
            break;
    }
}

int main() {
    const int nt = 4;
    vector<thread> threads;

    cout_sem.acquire();
    cout << "Обчислення розпочато.\n";
    cout.flush();
    cout_sem.release();

    for (int i = 0; i < nt; ++i) {
        threads.emplace_back(worker, i);
    }

    latch_main_wait.wait();

    cout_sem.acquire();
    cout << "Обчислення завершено.\n";
    cout.flush();
    cout_sem.release();


    for (auto& th : threads) {
        if (th.joinable()) {
            th.join();
        }
    }

    return 0;
}
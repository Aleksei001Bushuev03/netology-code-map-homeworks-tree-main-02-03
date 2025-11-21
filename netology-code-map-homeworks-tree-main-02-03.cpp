#include <iostream>
#include <mutex>
#include <thread>

class Data
{
public:
    int value;
    std::mutex m;

    Data(int v) : value(v) {}
};

void swap_data_lock(Data& a, Data& b)
{
    if (&a == &b) return;

    std::lock(a.m, b.m);

    std::lock_guard<std::mutex> lock1(a.m, std::adopt_lock);
    std::lock_guard<std::mutex> lock2(b.m, std::adopt_lock);

    std::swap(a.value, b.value);
}

void swap_data_scoped(Data& a, Data& b)
{
    if (&a == &b) return;

    std::scoped_lock lock(a.m, b.m);

    std::swap(a.value, b.value);
}

void swap_data_unique(Data& a, Data& b)
{
    if (&a == &b) return;

    std::unique_lock<std::mutex> lock1(a.m, std::defer_lock);
    std::unique_lock<std::mutex> lock2(b.m, std::defer_lock);

    std::lock(lock1, lock2);

    std::swap(a.value, b.value);
}

int main()
{
    setlocale(LC_ALL, "ru");

    Data d1(10);
    Data d2(20);

    std::cout << "До обмена: " << d1.value << ", " << d2.value << "\n";

    swap_data_lock(d1, d2);
    std::cout << "После lock: " << d1.value << ", " << d2.value << "\n";

    swap_data_scoped(d1, d2);
    std::cout << "После scoped_lock: " << d1.value << ", " << d2.value << "\n";

    swap_data_unique(d1, d2);
    std::cout << "После unique_lock: " << d1.value << ", " << d2.value << "\n";

    return 0;
}

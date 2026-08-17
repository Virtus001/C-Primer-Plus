// ilist.cpp -- use initializer_list (C++11 feature)
#include <iostream>
#include <initializer_list>

double sum(std::initializer_list<double> il);
double average(std::initializer_list<double> ril);

int main()
{
    using std::cout;
    cout << "List 1: sum = " << sum({2, 3, 4})
            << ", ave = " << average({2, 3, 4}) << std::endl;
    std::initializer_list<double> dl = {1.1, 2.2, 3.3, 4.4, 5.5};
    cout << "List 2: sum = " << sum(dl) << ", ave = " << average(dl) << std::endl;
    /**
     * std::initializer_list 本身只是保存了指向临时数组的指针和长度，
     * 而用花括号直接给 dl 赋值（dl = {16.0, ...};）会创建一个临时数组，
     * 该数组的生命周期只到该赋值语句的结束（直到分号），之后临时数组被销毁，
     * dl 就变成悬空指针，后续使用就是未定义行为，所以“看起来没生效”或结果不稳定。
     */
    dl = {16.0, 25.0, 36.0, 40.0, 64.0};
    cout << "List 3: sum = " << sum(dl) << ", ave = " << average(dl) << std::endl;
    return 0;
}

double sum(std::initializer_list<double> il)
{
    double total = 0;
    for (auto p = il.begin(); p != il.end(); p++)
        total += *p;
    return total;
}

double average(std::initializer_list<double> ril)
{
    double tot = 0;
    int n = ril.size();
    double ave = 0.0;
    if (n > 0)
    {
        for (auto p = ril.begin(); p != ril.end(); p++)
            tot += *p;
        ave = tot / n;
    }
    return ave;
}

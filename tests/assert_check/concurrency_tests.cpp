#include <algorithm>
#include <array>
#include <iostream>
#include <mutex>
#include <sstream>
#include <chrono>
#include <functional>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "../support/test_utils.h"
#include "../support/concurrency_test_utils.h"
#include "1115_print_foobar_alternately.h"
#include "1116_print_zero_even_odd.h"
#include "1117_building_H2O.h"
#include "1195_fizz_buzz_multithreaded.h"
#include "1226_the_dining_philosophers.h"
#include "1279_traffic_light_controlled_intersection.h"
#include "1114_print_in_order.h"

namespace tests {
    void run_concurrency_tests() {
    // 1114. Print in Order
#if 1
    std::cout << "1114. Print in Order\n";
    {
        _1114_cv::Foo foo;

        auto printFirst = []() { std::cout << "first"; };
        auto printSecond = []() { std::cout << "second"; };
        auto printThird = []() { std::cout << "third"; };

        std::thread t1([&foo, &printFirst]() { foo.first(printFirst); });
        std::thread t3([&foo, &printThird]() { foo.third(printThird); });
        std::thread t2([&foo, &printSecond]() { foo.second(printSecond); });

        t1.join();
        t2.join();
        t3.join();

        custom_assert("firstsecondthird" == foo.getOutput());
        std::cout << '\n';
    }
    {
        _1114_atomic::Foo foo;

        auto printFirst = []() { std::cout << "first"; };
        auto printSecond = []() { std::cout << "second"; };
        auto printThird = []() { std::cout << "third"; };

        std::thread t1([&foo, &printFirst]() { foo.first(printFirst); });
        std::thread t2([&foo, &printSecond]() { foo.second(printSecond); });
        std::thread t3([&foo, &printThird]() { foo.third(printThird); });

        t1.join();
        t2.join();
        t3.join();

        custom_assert("firstsecondthird" == foo.getOutput());
        std::cout << '\n';
    }
#endif
    // 1115. Print FooBar Alternately
#if 1
    std::cout << "\n1115. Print FooBar Alternately\n";
    {
        _1115::FooBar foobar(1);

        std::function<void()> printFoo = []() { std::cout << "foo"; };
        std::function<void()> printBar = []() { std::cout << "bar"; };

        std::thread t1([&]() { foobar.foo(printFoo); });
        std::thread t2([&]() { foobar.bar(printBar); });

        t1.join();
        t2.join();

        custom_assert("foobar" == foobar.getOutput());
        std::cout << '\n';
    }
    {
        _1115::FooBar foobar(2);

        auto printFoo = []() { std::cout << "foo"; };
        auto printBar = []() { std::cout << "bar"; };

        std::thread t1([&]() { foobar.foo(printFoo); });
        std::thread t2([&]() { foobar.bar(printBar); });

        t1.join();
        t2.join();

        custom_assert("foobarfoobar" == foobar.getOutput());
        std::cout << '\n';
    }
#endif
    // 1116. Print Zero Even Odd
#if 1
    std::cout << "\n1116. Print Zero Even Odd\n";
    {
        _1116::ZeroEvenOdd zeroEvenOdd(2);

        std::function<void(int)> printNumber = [](int x) { std::cout << x; };

        std::thread a([&]() { zeroEvenOdd.zero(printNumber); });
        std::thread b([&]() { zeroEvenOdd.even(printNumber); });
        std::thread c([&]() { zeroEvenOdd.odd(printNumber); });

        a.join();
        b.join();
        c.join();

        custom_assert("0102" == zeroEvenOdd.getOutput());
        std::cout << '\n';
    }
    {
        _1116::ZeroEvenOdd zeroEvenOdd(5);

        std::function<void(int)> printNumber = [](int x) { std::cout << x; };

        std::thread a([&]() { zeroEvenOdd.zero(printNumber); });
        std::thread b([&]() { zeroEvenOdd.even(printNumber); });
        std::thread c([&]() { zeroEvenOdd.odd(printNumber); });

        a.join();
        b.join();
        c.join();

        custom_assert("0102030405" == zeroEvenOdd.getOutput());
        std::cout << '\n';
    }
#endif
    // 1117. Building H2O
#if 1
    std::cout << "\n1117. Building H2O\n";
    {
        _1117::H2O h2o;

        auto printHydrogen = []() { std::cout << "H"; };
        auto printOxygen = []() { std::cout << "O"; };

        std::thread hydrogen1([&h2o, &printHydrogen]() { h2o.hydrogen(printHydrogen); });
        std::thread hydrogen2([&h2o, &printHydrogen]() { h2o.hydrogen(printHydrogen); });
        std::thread oxygen([&h2o, &printOxygen]() { h2o.oxygen(printOxygen); });

        hydrogen1.join();
        hydrogen2.join();
        oxygen.join();

        custom_assert("HHO" == h2o.getOutput());
        std::cout << '\n';
    }
    {
        _1117::H2O h2o;

        auto printHydrogen = []() { std::cout << "H"; };
        auto printOxygen = []() { std::cout << "O"; };

        std::thread h1([&]() { h2o.hydrogen(printHydrogen); });
        std::thread h2([&]() { h2o.hydrogen(printHydrogen); });
        std::thread h3([&]() { h2o.hydrogen(printHydrogen); });
        std::thread h4([&]() { h2o.hydrogen(printHydrogen); });
        std::thread o1([&]() { h2o.oxygen(printOxygen); });
        std::thread o2([&]() { h2o.oxygen(printOxygen); });

        h1.join(); h2.join(); h3.join(); h4.join();
        o1.join(); o2.join();

        std::string out = h2o.getOutput();
        custom_assert(6 == out.size());

        auto isValidH2O = [](const std::string& s) {
            for (size_t i = 0; i < s.size(); i += 3) {
                std::string molecule = s.substr(i, 3);
                auto h = std::count(molecule.begin(), molecule.end(), 'H');
                auto o = std::count(molecule.begin(), molecule.end(), 'O');

                if (h != 2 || o != 1)
                    return false;
            }
            return true;
            };

        custom_assert(isValidH2O(out));
        std::cout << '\n';
    }
    {
        _1117::H2O h2o;

        auto printHydrogen = []() { std::cout << "H"; };
        auto printOxygen = []() { std::cout << "O"; };

        std::vector<std::thread> threads;

        std::string water = "OOHHHHHHO"; //Input
        for (char c : water) {
            if (c == 'H')
                threads.emplace_back([&]() { h2o.hydrogen(printHydrogen); });
            else
                threads.emplace_back([&]() { h2o.oxygen(printOxygen); });
        }

        for (auto& t : threads) {
            t.join();
        }

        std::string out = h2o.getOutput();
        custom_assert(out.size() == water.size());

        auto isValidH2O = [](const std::string& s) {
            for (size_t i = 0; i < s.size(); i += 3) {
                std::string molecule = s.substr(i, 3);
                auto h = std::count(molecule.begin(), molecule.end(), 'H');
                auto o = std::count(molecule.begin(), molecule.end(), 'O');

                if (h != 2 || o != 1) return false;
            }
            return true;
            };

        custom_assert(isValidH2O(out));
        std::cout << '\n';
    }
#endif
    // 1195. Fizz Buzz Multithreaded
#if 1
    std::cout << "\n1195. Fizz Buzz Multithreaded\n";
    {
        _1195::FizzBuzz fizzbuzz(15);

        auto printFizz = []() { std::cout << "fizz"; };
        auto printBuzz = []() { std::cout << "buzz"; };
        auto printFizzBuzz = []() { std::cout << "fizzbuzz"; };
        std::function<void(int)> printNumber = [](int x) { std::cout << x; };

        std::thread a([&]() { fizzbuzz.fizz(printFizz); });
        std::thread b([&]() { fizzbuzz.buzz(printBuzz); });
        std::thread c([&]() { fizzbuzz.fizzbuzz(printFizzBuzz); });
        std::thread d([&]() { fizzbuzz.number(printNumber); });

        a.join();
        b.join();
        c.join();
        d.join();

        custom_assert("12fizz4buzzfizz78fizzbuzz11fizz1314fizzbuzz" == fizzbuzz.getOutput());
        std::cout << '\n';
    }
    {
        _1195::FizzBuzz fizzbuzz(5);

        auto printFizz = []() { std::cout << "fizz"; };
        auto printBuzz = []() { std::cout << "buzz"; };
        auto printFizzBuzz = []() { std::cout << "fizzbuzz"; };
        std::function<void(int)> printNumber = [](int x) { std::cout << x; };

        std::thread a([&]() { fizzbuzz.fizz(printFizz); });
        std::thread b([&]() { fizzbuzz.buzz(printBuzz); });
        std::thread c([&]() { fizzbuzz.fizzbuzz(printFizzBuzz); });
        std::thread d([&]() { fizzbuzz.number(printNumber); });

        a.join();
        b.join();
        c.join();
        d.join();

        custom_assert("12fizz4buzz" == fizzbuzz.getOutput());
        std::cout << '\n';
    }
#endif
    // 1226. The Dining Philosophers
#if 1
    std::cout << "\n1226. The Dining Philosophers\n";
    {
        _1226::DiningPhilosophers diningPhilosophers;
        std::ostringstream output;
        std::vector<Action> log_verify;
        std::mutex log_mtx;
        std::mutex out_mtx;
        bool first = true;

        auto record = [&](int idPhilosopher, int fork, int operation) {
            std::lock_guard<std::mutex> lock(log_mtx);
            log_verify.push_back({ idPhilosopher, fork, operation });
            };

        auto log = [&](int idPhilosopher, int fork, int operation, const std::string& msg) {
            std::lock_guard<std::mutex> lock(out_mtx);
            if (!first) {
                output << ", ";
            }

            output << "[" << idPhilosopher << "," << fork << "," << operation << "]";
            first = false;
            std::cout << msg << "\n";

            record(idPhilosopher, fork, operation);
            };

        output << '[';

        std::vector<std::thread> threads;

        for (int i = 0; i < 5; ++i) {
            threads.emplace_back([&, i]() {
                diningPhilosophers.wantsToEat(i,
                    [&, i]() { log(i, 2, 1, std::to_string(i) + " philosopher pick right fork"); }, // pick right
                    [&, i]() { log(i, 1, 1, std::to_string(i) + " philosopher pick left fork"); },  // pick left
                    [&, i]() { log(i, 0, 3, std::to_string(i) + " philosopher eat"); },             // eat
                    [&, i]() { log(i, 1, 2, std::to_string(i) + " philosopher put left fork"); },   // put left
                    [&, i]() { log(i, 2, 2, std::to_string(i) + " philosopher put right fork"); }   // put right
                    );
                }
            );
        }

        for (auto& t : threads) {
            t.join();
        }

        output << ']';

        std::cout << output.str() << std::endl;

        verify_logic(log_verify);
    }
#endif
    // 1279. Traffic Light Controlled Intersection
#if 1
    std::cout << "\n1279. Traffic Light Controlled Intersection\n";
    {
        enum class Road : char { A = 'A', B = 'B' };
        auto roadName = [](int road) { return (road == 1) ? static_cast<char>(Road::A) : static_cast<char>(Road::B); };

        {
            _1279::TrafficLight trafficLight;
            std::vector<std::thread> threads;
            std::vector<std::pair<int, char>> cars = { { 1, 1 },{ 3, 1 },{ 5, 1 },{ 2, 2 },{ 4, 2 } };
            std::array<int, 5> directions = { 2, 1, 2, 4, 3 };
            std::array<int, 5> arrivalTimes = { 10, 20, 30, 40, 50 };

            for (int i = 0; i < 5; ++i) {
                int car = cars[i].first;
                int road = cars[i].second;
                int direction = directions[i];
                int arrival = arrivalTimes[i];

                threads.emplace_back([=, &trafficLight]() {
                    std::this_thread::sleep_for(std::chrono::milliseconds(arrival));

                    auto crossCar = [=]() { std::cout << "Car " << car << " Has Passed Road " << roadName(road) << " In Direction " << direction << std::endl; };
                    auto turnGreen = [=]() { std::cout << "Traffic Light On Road " << roadName(road) << " Is Green" << std::endl; };

                    trafficLight.carArrived(car, road, direction, turnGreen, crossCar);
                    }
                );
            }

            for (auto& t : threads) {
                t.join();
            }
        }
        std::cout << '\n';
        {
            _1279::TrafficLight trafficLight;
            std::vector<std::thread> threads;
            std::vector<std::pair<int, char>> cars = { { 1, 1 },{ 2, 2 },{ 3, 1 },{ 4, 2 },{ 5, 1 } };
            int directions[] = { 2, 4, 3, 3, 1 };
            int arrivalTimes[] = { 10, 20, 30, 40, 40 };

            for (int i = 0; i < cars.size(); ++i) {
                int car = cars[i].first;
                int road = cars[i].second;
                int direction = directions[i];
                int arrival = arrivalTimes[i];

                threads.emplace_back([=, &trafficLight]() {
                    std::this_thread::sleep_for(std::chrono::milliseconds(arrival));

                    auto crossCar = [=]() { std::cout << "Car " << car << " Has Passed Road " << roadName(road) << " In Direction " << direction << std::endl; };
                    auto turnGreen = [=]() { std::cout << "Traffic Light On Road " << roadName(road) << " Is Green" << std::endl; };

                    trafficLight.carArrived(car, road, direction, turnGreen, crossCar);
                    }
                );
            }

            for (auto& t : threads) {
                t.join();
            }
        }
    }
#endif
    }
}

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <atomic>
#include <barrier>
#include <chrono>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "1114_print_in_order.h"
#include "1115_print_foobar_alternately.h"
#include "1116_print_zero_even_odd.h"
#include "1117_building_H2O.h"
#include "1195_fizz_buzz_multithreaded.h"
#include "1226_the_dining_philosophers.h"
#include "1279_traffic_light_controlled_intersection.h"

namespace {
    template <typename Foo>
    void checkPrintInOrder(Foo& foo) {
        std::string callbackOutput;
        std::mutex outputMutex;
        auto append = [&](const std::string& value) {
            std::lock_guard<std::mutex> lock(outputMutex);
            callbackOutput += value;
        };

        std::thread third([&] { foo.third([&] { append("third"); }); });
        std::thread second([&] { foo.second([&] { append("second"); }); });
        std::thread first([&] { foo.first([&] { append("first"); }); });

        first.join();
        second.join();
        third.join();

        REQUIRE(callbackOutput == "firstsecondthird");
        REQUIRE(foo.getOutput() == "firstsecondthird");
    }
}

TEST_CASE("Print in Order serializes callbacks in the required order", "[concurrency]") {
    SECTION("condition variable implementation") {
        _1114_cv::Foo foo;
        checkPrintInOrder(foo);
    }

    SECTION("atomic implementation") {
        _1114_atomic::Foo foo;
        checkPrintInOrder(foo);
    }
}

TEST_CASE("FooBar alternates its callbacks", "[concurrency]") {
    _1115::FooBar fooBar(4);
    std::string callbackOutput;
    std::mutex outputMutex;
    auto append = [&](const std::string& value) {
        std::lock_guard<std::mutex> lock(outputMutex);
        callbackOutput += value;
    };

    std::thread bar([&] { fooBar.bar([&] { append("bar"); }); });
    std::thread foo([&] { fooBar.foo([&] { append("foo"); }); });

    foo.join();
    bar.join();

    REQUIRE(callbackOutput == "foobarfoobarfoobarfoobar");
    REQUIRE(fooBar.getOutput() == callbackOutput);
}

TEST_CASE("ZeroEvenOdd emits zero before each increasing number", "[concurrency]") {
    _1116::ZeroEvenOdd zeroEvenOdd(6);
    auto printNumber = [](int) {};

    std::thread zero([&] { zeroEvenOdd.zero(printNumber); });
    std::thread even([&] { zeroEvenOdd.even(printNumber); });
    std::thread odd([&] { zeroEvenOdd.odd(printNumber); });

    zero.join();
    even.join();
    odd.join();

    REQUIRE(zeroEvenOdd.getOutput() == "010203040506");
}

TEST_CASE("Building H2O releases complete groups of two hydrogens and one oxygen", "[concurrency]") {
    _1117::H2O water;
    const std::string arrivals = "OOHHHH";
    std::vector<std::thread> threads;

    for (char atom : arrivals) {
        if (atom == 'H') {
            threads.emplace_back([&] { water.hydrogen([] {}); });
        } else {
            threads.emplace_back([&] { water.oxygen([] {}); });
        }
    }

    for (auto& thread : threads) {
        thread.join();
    }

    const std::string output = water.getOutput();
    REQUIRE(output.size() == arrivals.size());

    for (std::size_t i = 0; i < output.size(); i += 3) {
        const std::string molecule = output.substr(i, 3);
        REQUIRE(std::count(molecule.begin(), molecule.end(), 'H') == 2);
        REQUIRE(std::count(molecule.begin(), molecule.end(), 'O') == 1);
    }
}

TEST_CASE("FizzBuzz emits the sequence through fifteen", "[concurrency]") {
    _1195::FizzBuzz fizzBuzz(15);

    std::thread fizz([&] { fizzBuzz.fizz([] {}); });
    std::thread buzz([&] { fizzBuzz.buzz([] {}); });
    std::thread fizzBuzzThread([&] { fizzBuzz.fizzbuzz([] {}); });
    std::thread number([&] { fizzBuzz.number([](int) {}); });

    fizz.join();
    buzz.join();
    fizzBuzzThread.join();
    number.join();

    REQUIRE(fizzBuzz.getOutput() == "12fizz4buzzfizz78fizzbuzz11fizz1314fizzbuzz");
}

TEST_CASE("Dining Philosophers pick up and release both forks around eating", "[concurrency]") {
    _1226::DiningPhilosophers philosophers;
    std::mutex eventsMutex;
    std::vector<std::array<int, 2>> events;
    std::vector<std::thread> threads;

    for (int philosopher = 0; philosopher < 5; ++philosopher) {
        threads.emplace_back([&, philosopher] {
            auto record = [&](int action) {
                std::lock_guard<std::mutex> lock(eventsMutex);
                events.push_back({ philosopher, action });
            };
            philosophers.wantsToEat(
                philosopher,
                [&] { record(1); },
                [&] { record(2); },
                [&] { record(3); },
                [&] { record(4); },
                [&] { record(5); });
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    std::array<int, 5> forkOwners{ -1, -1, -1, -1, -1 };
    std::array<bool, 5> leftPicked{};
    std::array<bool, 5> rightPicked{};
    std::array<bool, 5> ate{};
    std::array<bool, 5> leftPut{};
    std::array<bool, 5> rightPut{};

    for (const auto& [philosopher, action] : events) {
        const int leftFork = philosopher;
        const int rightFork = (philosopher + 1) % 5;
        switch (action) {
        case 1:
            REQUIRE(forkOwners[leftFork] == -1);
            forkOwners[leftFork] = philosopher;
            leftPicked[philosopher] = true;
            break;
        case 2:
            REQUIRE(forkOwners[rightFork] == -1);
            forkOwners[rightFork] = philosopher;
            rightPicked[philosopher] = true;
            break;
        case 3:
            REQUIRE(leftPicked[philosopher]);
            REQUIRE(rightPicked[philosopher]);
            REQUIRE_FALSE(ate[philosopher]);
            ate[philosopher] = true;
            break;
        case 4:
            REQUIRE(ate[philosopher]);
            REQUIRE(forkOwners[leftFork] == philosopher);
            forkOwners[leftFork] = -1;
            leftPut[philosopher] = true;
            break;
        case 5:
            REQUIRE(ate[philosopher]);
            REQUIRE(forkOwners[rightFork] == philosopher);
            forkOwners[rightFork] = -1;
            rightPut[philosopher] = true;
            break;
        default:
            FAIL("Unexpected philosopher callback");
        }
    }

    for (int philosopher = 0; philosopher < 5; ++philosopher) {
        REQUIRE(leftPicked[philosopher]);
        REQUIRE(rightPicked[philosopher]);
        REQUIRE(ate[philosopher]);
        REQUIRE(leftPut[philosopher]);
        REQUIRE(rightPut[philosopher]);
    }
    REQUIRE(std::all_of(forkOwners.begin(), forkOwners.end(), [](int owner) { return owner == -1; }));
}

TEST_CASE("Traffic light changes only when a car arrives on the other road", "[concurrency]") {
    _1279::TrafficLight trafficLight;
    struct Event {
        bool changesLight;
        int road;
    };
    std::mutex eventsMutex;
    std::vector<Event> events;
    std::atomic<int> activeCars{};
    std::atomic<int> maxActiveCars{};
    std::barrier startLine(4);
    std::vector<std::thread> cars;

    const std::array<int, 4> roads{ 1, 2, 2, 1 };
    for (int i = 0; i < static_cast<int>(roads.size()); ++i) {
        cars.emplace_back([&, i] {
            startLine.arrive_and_wait();
            const int road = roads[i];
            trafficLight.carArrived(i + 1, road, 1,
                [&] {
                    std::lock_guard<std::mutex> lock(eventsMutex);
                    events.push_back({ true, road });
                },
                [&] {
                    const int active = activeCars.fetch_add(1) + 1;
                    int observedMaximum = maxActiveCars.load();
                    while (active > observedMaximum &&
                        !maxActiveCars.compare_exchange_weak(observedMaximum, active)) {
                    }
                    {
                        std::lock_guard<std::mutex> lock(eventsMutex);
                        events.push_back({ false, road });
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                    activeCars.fetch_sub(1);
                });
        });
    }

    for (auto& car : cars) {
        car.join();
    }

    int greenRoad = 1;
    int crossings = 0;
    int lightChanges = 0;
    for (const auto& event : events) {
        if (event.changesLight) {
            REQUIRE(event.road != greenRoad);
            greenRoad = event.road;
            ++lightChanges;
        } else {
            REQUIRE(event.road == greenRoad);
            ++crossings;
        }
    }

    REQUIRE(crossings == 4);
    REQUIRE(lightChanges >= 1);
    REQUIRE(maxActiveCars == 1);
}

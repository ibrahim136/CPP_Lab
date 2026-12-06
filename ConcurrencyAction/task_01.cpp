#include <iostream>
#include <thread>
#include <future>
#include <cmath>

double firstFormula(double x)
{
    return std::exp(std::pow(std::sin(x), 2) +
                    std::pow(std::cos(x), 2) - 1.0);
}

double secondFormula(double y)
{
    return std::sqrt(std::pow(y, 2) +
                     std::pow(std::sin(y), 2) +
                     std::pow(std::cos(y), 2) - 1.0);
}

int main()
{
    // define 2 pairs std::promise<double> && std::future<double>
    std::promise<double> first_promise;
    std::promise<double> second_promise;
    std::future<double> first_future = first_promise.get_future();
    std::future<double> second_future = second_promise.get_future();
    // Thread 1: Calculate the first formula.
    std::thread producer([&]()
    {
        double result = firstFormula(3.14);

        std::cout << "First formula result: "
                  << result << '\n';

        first_promise.set_value(result);
    });

    // Thread 2: Calculate the second formula.
    std::thread consumer([&]()
    {
        // get FUTUUUUURE of first promise
        double first_future_input_for_second_thread = first_future.get();
        double secondResult = secondFormula(first_future_input_for_second_thread);

        // set second promise 
        second_promise.set_value(secondResult);
    });

    // retrieve and print the final result using second FUTUUUURE 
    double second_future_input_for_main_thread = second_future.get();
    std::cout << "the final result: " << second_future_input_for_main_thread;
    producer.join();
    consumer.join();

    return 0;
}